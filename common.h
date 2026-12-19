#ifndef LABCARE_COMMON_H
#define LABCARE_COMMON_H

#include <stddef.h>

#define MAX_EQUIPMENT 100
#define MAX_BOOKINGS 500
#define MAX_MAINTENANCE 300

#define NAME_LEN 50
#define LAB_LEN 40
#define ID_TEXT_LEN 30
#define DATE_LEN 11
#define SLOT_LEN 24
#define ISSUE_LEN 120
#define PERSON_LEN 50
#define NOTE_LEN 160

#define EQUIPMENT_FILE "equipment.dat"
#define BOOKING_FILE "bookings.dat"
#define MAINTENANCE_FILE "maintenance.dat"

#define ID_SERIAL 1
#define ID_ASSET_TAG 2

#define EQ_AVAILABLE 1
#define EQ_UNDER_MAINTENANCE 2

#define BOOKING_ACTIVE 1
#define BOOKING_RETURNED 2
#define BOOKING_CANCELLED 3

#define MAINTENANCE_OPEN 0
#define MAINTENANCE_RESOLVED 1

/* Defined once in main.c and used by equipment.c: extern demonstration. */
extern int maxEquipment;

typedef union {
    char serialNumber[ID_TEXT_LEN];
    char assetTag[ID_TEXT_LEN];
} EquipmentIdentity;

typedef struct {
    int equipmentID;
    char name[NAME_LEN];
    char laboratory[LAB_LEN];
    int identityType;
    EquipmentIdentity identity;
    int usageCount;
    int maintenanceLimit;
    int status;
} Equipment;

typedef struct {
    int bookingID;
    int equipmentID;
    char studentName[PERSON_LEN];
    char bookingDate[DATE_LEN];
    char timeSlot[SLOT_LEN];
    int status;
} Booking;

typedef struct {
    int maintenanceID;
    int equipmentID;
    char issue[ISSUE_LEN];
    char reportedBy[PERSON_LEN];
    char technician[PERSON_LEN];
    char openedDate[DATE_LEN];
    char resolvedDate[DATE_LEN];
    char resolutionNote[NOTE_LEN];
    int status;
} MaintenanceRecord;

#endif
