#include "reports.h"
#include "booking.h"
#include "equipment.h"
#include "input.h"
#include "maintenance.h"
#include "common.h"

#include <stdio.h>

void report_equipment_history(void)
{
    int equipmentID;
    int i;
    int foundBooking = 0;
    int foundMaintenance = 0;
    const Equipment *item;

    if (!input_read_int("Equipment ID for history: ", 1, 999999, &equipmentID)) return;
    item = equipment_find(equipmentID);
    if (item == NULL) {
        printf("Equipment ID not found.\n");
        return;
    }

    printf("\n================ EQUIPMENT HISTORY ================\n");
    equipment_print_record(item);
    printf("\nBOOKING HISTORY\n");
    for (i = 0; i < booking_count(); i++) {
        const Booking *booking = booking_at(i);
        if (booking != NULL && booking->equipmentID == equipmentID) {
            const char *status = "UNKNOWN";
            if (booking->status == BOOKING_ACTIVE) status = "ACTIVE";
            else if (booking->status == BOOKING_RETURNED) status = "RETURNED";
            else if (booking->status == BOOKING_CANCELLED) status = "CANCELLED";
            printf("Booking #%d | %s | %s | %s | %s\n",
                   booking->bookingID, booking->studentName,
                   booking->bookingDate, booking->timeSlot, status);
            foundBooking = 1;
        }
    }
    if (!foundBooking) printf("No booking history recorded.\n");

    printf("\nMAINTENANCE HISTORY\n");
    for (i = 0; i < maintenance_count(); i++) {
        const MaintenanceRecord *record = maintenance_at(i);
        if (record != NULL && record->equipmentID == equipmentID) {
            printf("Maintenance #%d | %s | Opened: %s | %s\n",
                   record->maintenanceID, record->issue, record->openedDate,
                   record->status == MAINTENANCE_OPEN ? "OPEN" : "RESOLVED");
            foundMaintenance = 1;
        }
    }
    if (!foundMaintenance) printf("No maintenance history recorded.\n");
    printf("====================================================\n");
}

void report_lab_summary(void)
{
    int i;
    int available = 0;
    int underMaintenance = 0;
    int totalUsage = 0;
    int highestUsage = -1;
    int highestID = 0;

    for (i = 0; i < equipment_count(); i++) {
        const Equipment *item = equipment_at(i);
        if (item == NULL) continue;
        if (item->status == EQ_AVAILABLE) available++;
        else if (item->status == EQ_UNDER_MAINTENANCE) underMaintenance++;
        totalUsage += item->usageCount;
        if (item->usageCount > highestUsage) {
            highestUsage = item->usageCount;
            highestID = item->equipmentID;
        }
    }

    printf("\n================ LABCARE SUMMARY REPORT ================\n");
    printf("Total registered equipment : %d\n", equipment_count());
    printf("Available equipment        : %d\n", available);
    printf("Under maintenance          : %d\n", underMaintenance);
    printf("Total completed uses       : %d\n", totalUsage);
    if (highestUsage >= 0) {
        printf("Highest usage equipment ID : %d (%d uses)\n", highestID, highestUsage);
    } else {
        printf("Highest usage equipment ID : N/A\n");
    }
    printf("\nBOOKING STATISTICS\n");
    printf("Total booking records      : %d\n", booking_count());
    printf("Active bookings            : %d\n", booking_count_by_status(BOOKING_ACTIVE));
    printf("Returned bookings          : %d\n", booking_count_by_status(BOOKING_RETURNED));
    printf("Cancelled bookings         : %d\n", booking_count_by_status(BOOKING_CANCELLED));
    printf("\nMAINTENANCE STATISTICS\n");
    printf("Total maintenance records  : %d\n", maintenance_count());
    printf("Open maintenance records   : %d\n", maintenance_count_by_status(MAINTENANCE_OPEN));
    printf("Resolved records           : %d\n", maintenance_count_by_status(MAINTENANCE_RESOLVED));
    printf("==========================================================\n");
}
