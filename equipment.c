#include "equipment.h"
#include "input.h"

#include <stdio.h>
#include <string.h>

/* static keeps inventory storage private to this module. */
static Equipment equipmentRecords[MAX_EQUIPMENT];
static int equipmentCountValue = 0;

static int equipment_load(void)
{
    FILE *file = fopen(EQUIPMENT_FILE, "rb");
    size_t count;

    if (file == NULL) {
        equipmentCountValue = 0;
        return 1; /* First run: no data file yet. */
    }
    count = fread(equipmentRecords, sizeof(Equipment), MAX_EQUIPMENT, file);
    equipmentCountValue = (int)count;
    if (ferror(file)) {
        fclose(file);
        printf("Warning: equipment file could not be read completely.\n");
        return 0;
    }
    fclose(file);
    return 1;
}

int equipment_save(void)
{
    FILE *file = fopen(EQUIPMENT_FILE, "wb");
    size_t written;
    if (file == NULL) {
        perror("Could not open equipment file");
        return 0;
    }
    written = fwrite(equipmentRecords, sizeof(Equipment),
                     (size_t)equipmentCountValue, file);
    if (fclose(file) != 0 || written != (size_t)equipmentCountValue) {
        printf("Error: equipment records were not fully saved.\n");
        return 0;
    }
    return 1;
}

void equipment_initialize(void)
{
    if (equipment_load()) {
        printf("Equipment records loaded: %d\n", equipmentCountValue);
    }
}

Equipment *equipment_find(int equipmentID)
{
    register int i;
    for (i = 0; i < equipmentCountValue; i++) {
        if (equipmentRecords[i].equipmentID == equipmentID) {
            return &equipmentRecords[i];
        }
    }
    return NULL;
}

const Equipment *equipment_at(int index)
{
    if (index < 0 || index >= equipmentCountValue) {
        return NULL;
    }
    return &equipmentRecords[index];
}

int equipment_count(void)
{
    return equipmentCountValue;
}

static const char *equipment_status_text(int status)
{
    if (status == EQ_AVAILABLE) {
        return "AVAILABLE";
    }
    if (status == EQ_UNDER_MAINTENANCE) {
        return "UNDER MAINTENANCE";
    }
    return "UNKNOWN";
}

void equipment_print_record(const Equipment *item)
{
    if (item == NULL) {
        return;
    }
    printf("Equipment ID      : %d\n", item->equipmentID);
    printf("Name              : %s\n", item->name);
    printf("Laboratory        : %s\n", item->laboratory);
    if (item->identityType == ID_SERIAL) {
        printf("Serial number     : %s\n", item->identity.serialNumber);
    } else {
        printf("Asset tag         : %s\n", item->identity.assetTag);
    }
    printf("Completed uses    : %d\n", item->usageCount);
    printf("Maintenance limit : %d\n", item->maintenanceLimit);
    printf("Status            : %s\n", equipment_status_text(item->status));
}

void equipment_add(void)
{
    /* auto is explicit here for the assignment's storage-class demonstration. */
    auto Equipment newItem;
    int identityChoice;
    static int registrationsThisSession = 0;

    memset(&newItem, 0, sizeof(newItem));
    if (equipmentCountValue >= maxEquipment ||
        equipmentCountValue >= MAX_EQUIPMENT) {
        printf("Equipment capacity is full.\n");
        return;
    }

    if (!input_read_int("Equipment ID: ", 1, 999999, &newItem.equipmentID)) return;
    if (equipment_find(newItem.equipmentID) != NULL) {
        printf("That equipment ID already exists.\n");
        return;
    }
    if (!input_read_text("Equipment name: ", newItem.name, sizeof(newItem.name))) return;
    if (!input_read_text("Laboratory name: ", newItem.laboratory,
                         sizeof(newItem.laboratory))) return;

    printf("Identification type: 1. Serial number  2. Asset tag\n");
    if (!input_read_int("Choose type: ", 1, 2, &identityChoice)) return;
    newItem.identityType = identityChoice;
    if (identityChoice == ID_SERIAL) {
        if (!input_read_text("Serial number: ", newItem.identity.serialNumber,
                             sizeof(newItem.identity.serialNumber))) return;
    } else {
        if (!input_read_text("Asset tag: ", newItem.identity.assetTag,
                             sizeof(newItem.identity.assetTag))) return;
    }
    if (!input_read_int("Maintenance alert after how many completed uses? ",
                        1, 9999, &newItem.maintenanceLimit)) return;

    newItem.usageCount = 0;
    newItem.status = EQ_AVAILABLE;
    equipmentRecords[equipmentCountValue] = newItem;
    equipmentCountValue++;

    if (!equipment_save()) {
        equipmentCountValue--;
        printf("Registration cancelled because the record could not be saved.\n");
        return;
    }
    registrationsThisSession++;
    printf("Equipment registered successfully.\n");
    printf("Registrations in this session: %d\n", registrationsThisSession);
}

void equipment_display_all(void)
{
    int i;
    if (equipmentCountValue == 0) {
        printf("No equipment records are available.\n");
        return;
    }
    printf("\n========== EQUIPMENT INVENTORY (%d) ==========\n",
           equipmentCountValue);
    for (i = 0; i < equipmentCountValue; i++) {
        printf("\n----------------------------------------------\n");
        equipment_print_record(&equipmentRecords[i]);
    }
}

void equipment_search(void)
{
    int id;
    Equipment *item;
    if (!input_read_int("Enter equipment ID: ", 1, 999999, &id)) return;
    item = equipment_find(id);
    if (item == NULL) {
        printf("No equipment found with ID %d.\n", id);
        return;
    }
    printf("\nEquipment record found:\n");
    equipment_print_record(item);
}

int equipment_set_status(int equipmentID, int status)
{
    Equipment *item = equipment_find(equipmentID);
    int oldStatus;
    if (item == NULL || (status != EQ_AVAILABLE && status != EQ_UNDER_MAINTENANCE)) {
        return 0;
    }
    oldStatus = item->status;
    item->status = status;
    if (!equipment_save()) {
        item->status = oldStatus;
        return 0;
    }
    return 1;
}

int equipment_increment_usage(int equipmentID)
{
    Equipment *item = equipment_find(equipmentID);
    if (item == NULL) return 0;
    item->usageCount++;
    if (!equipment_save()) {
        item->usageCount--;
        return 0;
    }
    return 1;
}

int equipment_reset_usage(int equipmentID)
{
    Equipment *item = equipment_find(equipmentID);
    int oldCount;
    if (item == NULL) return 0;
    oldCount = item->usageCount;
    item->usageCount = 0;
    if (!equipment_save()) {
        item->usageCount = oldCount;
        return 0;
    }
    return 1;
}


/* Academic demonstration: union members occupy the same memory. */
void equipment_union_demo(void)
{
    EquipmentIdentity identity;

    memset(&identity, 0, sizeof(identity));
    strcpy(identity.serialNumber, "SERIAL-1001");
    printf("\nUNION SHARED-MEMORY DEMONSTRATION\n");
    printf("After writing serialNumber: %s\n", identity.serialNumber);

    strcpy(identity.assetTag, "ASSET-2026");
    printf("After writing assetTag:    %s\n", identity.assetTag);
    printf("Reading serialNumber now:  %s\n", identity.serialNumber);
    printf("The second write replaced the first value because both union members share memory.\n");
    printf("In equipment records, identityType tells LabCare which member is currently active.\n");
}
