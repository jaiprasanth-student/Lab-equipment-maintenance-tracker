#include "maintenance.h"
#include "booking.h"
#include "equipment.h"
#include "input.h"

#include <stdio.h>
#include <string.h>
#include <time.h>

static MaintenanceRecord maintenanceRecords[MAX_MAINTENANCE];
static int maintenanceCountValue = 0;
static int nextMaintenanceID = 1;

static void current_date(char date[DATE_LEN])
{
    time_t now = time(NULL);
    struct tm *local = localtime(&now);
    if (local == NULL) {
        strcpy(date, "0000-00-00");
        return;
    }
    (void)strftime(date, DATE_LEN, "%Y-%m-%d", local);
}

static void update_next_maintenance_id(void)
{
    int i;
    nextMaintenanceID = 1;
    for (i = 0; i < maintenanceCountValue; i++) {
        if (maintenanceRecords[i].maintenanceID >= nextMaintenanceID) {
            nextMaintenanceID = maintenanceRecords[i].maintenanceID + 1;
        }
    }
}

static int maintenance_load(void)
{
    FILE *file = fopen(MAINTENANCE_FILE, "rb");
    if (file == NULL) {
        maintenanceCountValue = 0;
        nextMaintenanceID = 1;
        return 1;
    }
    maintenanceCountValue = (int)fread(maintenanceRecords,
                                       sizeof(MaintenanceRecord),
                                       MAX_MAINTENANCE, file);
    if (ferror(file)) {
        fclose(file);
        printf("Warning: maintenance history could not be read completely.\n");
        return 0;
    }
    fclose(file);
    update_next_maintenance_id();
    return 1;
}

int maintenance_save(void)
{
    FILE *file = fopen(MAINTENANCE_FILE, "wb");
    size_t written;
    if (file == NULL) {
        perror("Could not open maintenance file");
        return 0;
    }
    written = fwrite(maintenanceRecords, sizeof(MaintenanceRecord),
                     (size_t)maintenanceCountValue, file);
    if (fclose(file) != 0 || written != (size_t)maintenanceCountValue) {
        printf("Error: maintenance records were not fully saved.\n");
        return 0;
    }
    return 1;
}

void maintenance_initialize(void)
{
    if (maintenance_load()) {
        printf("Maintenance records loaded: %d\n", maintenanceCountValue);
    }
}

int maintenance_count(void)
{
    return maintenanceCountValue;
}

const MaintenanceRecord *maintenance_at(int index)
{
    if (index < 0 || index >= maintenanceCountValue) return NULL;
    return &maintenanceRecords[index];
}

int maintenance_count_by_status(int status)
{
    int i;
    int count = 0;
    for (i = 0; i < maintenanceCountValue; i++) {
        if (maintenanceRecords[i].status == status) count++;
    }
    return count;
}

static int has_open_record(int equipmentID)
{
    int i;
    for (i = 0; i < maintenanceCountValue; i++) {
        if (maintenanceRecords[i].equipmentID == equipmentID &&
            maintenanceRecords[i].status == MAINTENANCE_OPEN) {
            return 1;
        }
    }
    return 0;
}

void maintenance_report_damage(void)
{
    MaintenanceRecord record;
    Equipment *item;
    int equipmentID;
    int cancelled;

    if (maintenanceCountValue >= MAX_MAINTENANCE) {
        printf("Maintenance record storage is full.\n");
        return;
    }
    if (!input_read_int("Equipment ID with a problem: ", 1, 999999, &equipmentID)) return;
    item = equipment_find(equipmentID);
    if (item == NULL) {
        printf("Equipment ID not found.\n");
        return;
    }
    if (has_open_record(equipmentID)) {
        printf("An open maintenance record already exists for this equipment.\n");
        return;
    }

    memset(&record, 0, sizeof(record));
    record.maintenanceID = nextMaintenanceID;
    record.equipmentID = equipmentID;
    if (!input_read_text("Describe the damage / issue: ", record.issue,
                         sizeof(record.issue))) return;
    if (!input_read_text("Reported by: ", record.reportedBy,
                         sizeof(record.reportedBy))) return;
    current_date(record.openedDate);
    record.status = MAINTENANCE_OPEN;

    maintenanceRecords[maintenanceCountValue] = record;
    maintenanceCountValue++;
    if (!maintenance_save()) {
        maintenanceCountValue--;
        printf("Damage report was not saved. Equipment status was not changed.\n");
        return;
    }
    if (!equipment_set_status(equipmentID, EQ_UNDER_MAINTENANCE)) {
        maintenanceCountValue--;
        (void)maintenance_save();
        printf("Damage report could not activate the safety lock; no open record was retained.\n");
        return;
    }
    nextMaintenanceID++;
    cancelled = booking_cancel_active_for_equipment(equipmentID);
    printf("Damage report recorded. Equipment safety lock is now active.\n");
    if (cancelled > 0) {
        printf("Active bookings cancelled for safety: %d\n", cancelled);
    }
    printf("Maintenance record ID: %d\n", record.maintenanceID);
}

void maintenance_check_alerts(void)
{
    int i;
    int alertsCreated = 0;
    for (i = 0; i < equipment_count(); i++) {
        const Equipment *item = equipment_at(i);
        MaintenanceRecord record;
        if (item == NULL || item->usageCount < item->maintenanceLimit ||
            item->status == EQ_UNDER_MAINTENANCE || has_open_record(item->equipmentID)) {
            continue;
        }
        if (maintenanceCountValue >= MAX_MAINTENANCE) {
            printf("Maintenance record storage is full; remaining alerts were skipped.\n");
            break;
        }
        memset(&record, 0, sizeof(record));
        record.maintenanceID = nextMaintenanceID;
        record.equipmentID = item->equipmentID;
        strcpy(record.issue, "Preventive maintenance due: usage threshold reached");
        strcpy(record.reportedBy, "LabCare automatic alert");
        current_date(record.openedDate);
        record.status = MAINTENANCE_OPEN;
        maintenanceRecords[maintenanceCountValue] = record;
        maintenanceCountValue++;
        if (!maintenance_save()) {
            maintenanceCountValue--;
            printf("Could not save a preventive maintenance alert.\n");
            break;
        }
        if (!equipment_set_status(item->equipmentID, EQ_UNDER_MAINTENANCE)) {
            maintenanceCountValue--;
            (void)maintenance_save();
            printf("Could not activate the safety lock; preventive alert was rolled back.\n");
            break;
        }
        nextMaintenanceID++;
        (void)booking_cancel_active_for_equipment(item->equipmentID);
        alertsCreated++;
    }
    if (alertsCreated == 0) {
        printf("No new usage-based maintenance alerts.\n");
    } else {
        printf("Preventive maintenance alerts created: %d\n", alertsCreated);
        printf("Affected equipment has been safety-locked.\n");
    }
}

void maintenance_resolve(void)
{
    int id;
    int i;
    int index = -1;
    int anotherOpen = 0;
    int equipmentID;
    MaintenanceRecord oldRecord;

    if (!input_read_int("Maintenance record ID to resolve: ", 1, 999999, &id)) return;
    for (i = 0; i < maintenanceCountValue; i++) {
        if (maintenanceRecords[i].maintenanceID == id &&
            maintenanceRecords[i].status == MAINTENANCE_OPEN) {
            index = i;
            break;
        }
    }
    if (index == -1) {
        printf("No open maintenance record found with that ID.\n");
        return;
    }
    oldRecord = maintenanceRecords[index];
    if (!input_read_text("Technician name: ", maintenanceRecords[index].technician,
                         sizeof(maintenanceRecords[index].technician))) return;
    if (!input_read_text("Repair / inspection notes: ",
                         maintenanceRecords[index].resolutionNote,
                         sizeof(maintenanceRecords[index].resolutionNote))) return;
    current_date(maintenanceRecords[index].resolvedDate);
    maintenanceRecords[index].status = MAINTENANCE_RESOLVED;
    if (!maintenance_save()) {
        maintenanceRecords[index] = oldRecord;
        printf("Resolution could not be saved.\n");
        return;
    }

    equipmentID = maintenanceRecords[index].equipmentID;
    for (i = 0; i < maintenanceCountValue; i++) {
        if (maintenanceRecords[i].equipmentID == equipmentID &&
            maintenanceRecords[i].status == MAINTENANCE_OPEN) {
            anotherOpen = 1;
            break;
        }
    }
    if (!anotherOpen) {
        if (equipment_reset_usage(equipmentID)) {
            if (equipment_set_status(equipmentID, EQ_AVAILABLE)) {
                printf("Equipment usage counter reset; equipment marked AVAILABLE.\n");
            } else {
                printf("Warning: maintenance resolved and usage reset, but equipment remains safety-locked.\n");
            }
        } else {
            printf("Warning: maintenance resolved, but the usage counter could not be reset.\n");
        }
    }
    printf("Maintenance record %d marked as RESOLVED.\n", id);
}

void maintenance_display_all(void)
{
    int i;
    if (maintenanceCountValue == 0) {
        printf("No maintenance records are available.\n");
        return;
    }
    printf("\n=============== MAINTENANCE REGISTER ===============\n");
    for (i = 0; i < maintenanceCountValue; i++) {
        const MaintenanceRecord *record = &maintenanceRecords[i];
        printf("\nRecord ID : %d\n", record->maintenanceID);
        printf("Equipment : %d\n", record->equipmentID);
        printf("Issue     : %s\n", record->issue);
        printf("Reported by: %s\n", record->reportedBy);
        printf("Opened    : %s\n", record->openedDate);
        printf("Status    : %s\n", record->status == MAINTENANCE_OPEN ? "OPEN" : "RESOLVED");
        if (record->status == MAINTENANCE_RESOLVED) {
            printf("Technician: %s\n", record->technician);
            printf("Resolved  : %s\n", record->resolvedDate);
            printf("Notes     : %s\n", record->resolutionNote);
        }
        printf("-----------------------------------------------------\n");
    }
}
