#ifndef LABCARE_MAINTENANCE_H
#define LABCARE_MAINTENANCE_H

#include "common.h"

void maintenance_initialize(void);
int maintenance_save(void);
void maintenance_report_damage(void);
void maintenance_check_alerts(void);
void maintenance_resolve(void);
void maintenance_display_all(void);
int maintenance_count(void);
const MaintenanceRecord *maintenance_at(int index);
int maintenance_count_by_status(int status);

#endif
