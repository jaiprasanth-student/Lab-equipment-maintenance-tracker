#include "booking.h"
#include "common.h"
#include "equipment.h"
#include "input.h"
#include "maintenance.h"
#include "reports.h"

#include <stdio.h>

/* One definition; common.h declares this with extern for other modules. */
int maxEquipment = MAX_EQUIPMENT;

static void display_main_menu(void)
{
    printf("\n=====================================================\n");
    printf("          LABCARE - LAB EQUIPMENT TRACKER\n");
    printf("=====================================================\n");
    printf(" 1. Register New Equipment\n");
    printf(" 2. Display Equipment Inventory\n");
    printf(" 3. Search Equipment\n");
    printf(" 4. Create Equipment Booking\n");
    printf(" 5. Return Equipment\n");
    printf(" 6. Display Booking Register\n");
    printf(" 7. Report Equipment Damage\n");
    printf(" 8. Check Usage-Based Maintenance Alerts\n");
    printf(" 9. Resolve Maintenance Record\n");
    printf("10. Display Maintenance Register\n");
    printf("11. View Equipment History\n");
    printf("12. Generate Laboratory Summary\n");
    printf("13. Demonstrate Union Shared Memory\n");
    printf("14. Exit\n");
    printf("=====================================================\n");
}

int main(void)
{
    int choice = 0;

    printf("\nWelcome to LabCare.\n");
    equipment_initialize();
    booking_initialize();
    maintenance_initialize();

    do {
        display_main_menu();
        if (!input_read_int("Select an option: ", 1, 14, &choice)) {
            printf("Input stream closed. Exiting LabCare.\n");
            break;
        }

        switch (choice) {
            case 1: equipment_add(); break;
            case 2: equipment_display_all(); break;
            case 3: equipment_search(); break;
            case 4: booking_create(); break;
            case 5: booking_return(); break;
            case 6: booking_display_all(); break;
            case 7: maintenance_report_damage(); break;
            case 8: maintenance_check_alerts(); break;
            case 9: maintenance_resolve(); break;
            case 10: maintenance_display_all(); break;
            case 11: report_equipment_history(); break;
            case 12: report_lab_summary(); break;
            case 13: equipment_union_demo(); break;
            case 14: printf("Thank you for using LabCare.\n"); break;
            default: printf("Invalid selection.\n"); break;
        }
    } while (choice != 14);

    return 0;
}
