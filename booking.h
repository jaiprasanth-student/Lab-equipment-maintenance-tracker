#ifndef LABCARE_BOOKING_H
#define LABCARE_BOOKING_H

#include "common.h"

void booking_initialize(void);
int booking_save(void);
void booking_create(void);
void booking_return(void);
void booking_display_all(void);
int booking_cancel_active_for_equipment(int equipmentID);
int booking_count(void);
const Booking *booking_at(int index);
int booking_count_by_status(int status);

#endif
