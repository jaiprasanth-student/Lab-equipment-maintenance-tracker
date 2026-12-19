#include "booking.h"
#include "equipment.h"
#include "input.h"

#include <stdio.h>
#include <string.h>

static Booking bookingRecords[MAX_BOOKINGS];
static int bookingCountValue = 0;
static int nextBookingID = 1;

static void update_next_booking_id(void)
{
    int i;
    nextBookingID = 1;
    for (i = 0; i < bookingCountValue; i++) {
        if (bookingRecords[i].bookingID >= nextBookingID) {
            nextBookingID = bookingRecords[i].bookingID + 1;
        }
    }
}

static int booking_load(void)
{
    FILE *file = fopen(BOOKING_FILE, "rb");
    if (file == NULL) {
        bookingCountValue = 0;
        nextBookingID = 1;
        return 1;
    }
    bookingCountValue = (int)fread(bookingRecords, sizeof(Booking), MAX_BOOKINGS, file);
    if (ferror(file)) {
        fclose(file);
        printf("Warning: booking history could not be read completely.\n");
        return 0;
    }
    fclose(file);
    update_next_booking_id();
    return 1;
}

int booking_save(void)
{
    FILE *file = fopen(BOOKING_FILE, "wb");
    size_t written;
    if (file == NULL) {
        perror("Could not open booking file");
        return 0;
    }
    written = fwrite(bookingRecords, sizeof(Booking), (size_t)bookingCountValue, file);
    if (fclose(file) != 0 || written != (size_t)bookingCountValue) {
        printf("Error: booking history was not fully saved.\n");
        return 0;
    }
    return 1;
}

void booking_initialize(void)
{
    if (booking_load()) {
        printf("Booking records loaded: %d\n", bookingCountValue);
    }
}

int booking_count(void)
{
    return bookingCountValue;
}

const Booking *booking_at(int index)
{
    if (index < 0 || index >= bookingCountValue) return NULL;
    return &bookingRecords[index];
}

int booking_count_by_status(int status)
{
    int i;
    int count = 0;
    for (i = 0; i < bookingCountValue; i++) {
        if (bookingRecords[i].status == status) count++;
    }
    return count;
}

static int time_slot_is_taken(int equipmentID, const char *date, const char *slot)
{
    int i;
    for (i = 0; i < bookingCountValue; i++) {
        if (bookingRecords[i].status == BOOKING_ACTIVE &&
            bookingRecords[i].equipmentID == equipmentID &&
            strcmp(bookingRecords[i].bookingDate, date) == 0 &&
            strcmp(bookingRecords[i].timeSlot, slot) == 0) {
            return 1;
        }
    }
    return 0;
}

void booking_create(void)
{
    Booking newBooking;
    Equipment *item;
    int equipmentID;

    memset(&newBooking, 0, sizeof(newBooking));
    if (bookingCountValue >= MAX_BOOKINGS) {
        printf("Booking storage is full.\n");
        return;
    }
    if (!input_read_int("Equipment ID to book: ", 1, 999999, &equipmentID)) return;
    item = equipment_find(equipmentID);
    if (item == NULL) {
        printf("Equipment ID not found. Register the equipment first.\n");
        return;
    }
    if (item->status != EQ_AVAILABLE) {
        printf("Booking blocked: this equipment is under maintenance.\n");
        return;
    }
    if (item->usageCount >= item->maintenanceLimit) {
        printf("Booking blocked: usage limit reached. Run maintenance alerts first.\n");
        return;
    }
    if (!input_read_text("Student / user name: ", newBooking.studentName,
                         sizeof(newBooking.studentName))) return;
    if (!input_read_date("Booking date (YYYY-MM-DD): ", newBooking.bookingDate)) return;
    if (!input_read_time_slot("Time slot (HH:MM-HH:MM): ", newBooking.timeSlot)) return;

    if (time_slot_is_taken(equipmentID, newBooking.bookingDate, newBooking.timeSlot)) {
        printf("Booking conflict: this equipment is already reserved for that slot.\n");
        return;
    }

    newBooking.bookingID = nextBookingID;
    newBooking.equipmentID = equipmentID;
    newBooking.status = BOOKING_ACTIVE;
    bookingRecords[bookingCountValue] = newBooking;
    bookingCountValue++;
    if (!booking_save()) {
        bookingCountValue--;
        printf("Booking was not created because saving failed.\n");
        return;
    }
    nextBookingID++;
    printf("Booking created successfully. Booking ID: %d\n", newBooking.bookingID);
}

void booking_return(void)
{
    int id;
    int i;
    int foundIndex = -1;
    if (!input_read_int("Booking ID to return: ", 1, 999999, &id)) return;
    for (i = 0; i < bookingCountValue; i++) {
        if (bookingRecords[i].bookingID == id &&
            bookingRecords[i].status == BOOKING_ACTIVE) {
            foundIndex = i;
            break;
        }
    }
    if (foundIndex == -1) {
        printf("No active booking was found with that ID.\n");
        return;
    }

    bookingRecords[foundIndex].status = BOOKING_RETURNED;
    if (!booking_save()) {
        bookingRecords[foundIndex].status = BOOKING_ACTIVE;
        printf("Return was not recorded because saving failed.\n");
        return;
    }
    if (!equipment_increment_usage(bookingRecords[foundIndex].equipmentID)) {
        bookingRecords[foundIndex].status = BOOKING_ACTIVE;
        if (!booking_save()) {
            printf("Critical warning: usage update failed and the booking rollback could not be saved.\n");
        } else {
            printf("Return was rolled back because the equipment usage count could not be updated.\n");
        }
        return;
    }
    printf("Equipment return recorded. Booking ID: %d\n", id);
}

void booking_display_all(void)
{
    int i;
    if (bookingCountValue == 0) {
        printf("No booking records are available.\n");
        return;
    }
    printf("\n================ BOOKING REGISTER ================\n");
    for (i = 0; i < bookingCountValue; i++) {
        const char *status = "UNKNOWN";
        if (bookingRecords[i].status == BOOKING_ACTIVE) status = "ACTIVE";
        else if (bookingRecords[i].status == BOOKING_RETURNED) status = "RETURNED";
        else if (bookingRecords[i].status == BOOKING_CANCELLED) status = "CANCELLED";
        printf("\nBooking ID : %d\n", bookingRecords[i].bookingID);
        printf("Equipment  : %d\n", bookingRecords[i].equipmentID);
        printf("User       : %s\n", bookingRecords[i].studentName);
        printf("Date       : %s\n", bookingRecords[i].bookingDate);
        printf("Time slot  : %s\n", bookingRecords[i].timeSlot);
        printf("Status     : %s\n", status);
        printf("---------------------------------------------------\n");
    }
}

int booking_cancel_active_for_equipment(int equipmentID)
{
    int i;
    int cancelled = 0;

    for (i = 0; i < bookingCountValue; i++) {
        if (bookingRecords[i].equipmentID == equipmentID &&
            bookingRecords[i].status == BOOKING_ACTIVE) {
            bookingRecords[i].status = BOOKING_CANCELLED;
            cancelled++;
        }
    }

    if (cancelled > 0 && !booking_save()) {
        /* Restore in-memory statuses if persistence fails. */
        for (i = 0; i < bookingCountValue; i++) {
            if (bookingRecords[i].equipmentID == equipmentID &&
                bookingRecords[i].status == BOOKING_CANCELLED) {
                bookingRecords[i].status = BOOKING_ACTIVE;
            }
        }
        printf("Warning: booking cancellations could not be saved; active bookings were restored.\n");
        return 0;
    }
    return cancelled;
}
