#ifndef LABCARE_EQUIPMENT_H
#define LABCARE_EQUIPMENT_H

#include "common.h"

void equipment_initialize(void);
int equipment_save(void);
void equipment_add(void);
void equipment_display_all(void);
void equipment_search(void);
void equipment_union_demo(void);
Equipment *equipment_find(int equipmentID);
const Equipment *equipment_at(int index);
int equipment_count(void);
int equipment_set_status(int equipmentID, int status);
int equipment_increment_usage(int equipmentID);
int equipment_reset_usage(int equipmentID);
void equipment_print_record(const Equipment *item);

#endif
