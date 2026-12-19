# LabCare – Laboratory Equipment Availability, Safety & Maintenance Tracker

LabCare is a menu-driven C application for maintaining a college laboratory equipment register. It supports equipment registration, booking and return records, damage reporting, safety locking, usage-based maintenance alerts, maintenance resolution, equipment history, and summary reports.

## Implemented modules

| Source file | Responsibility |
|---|---|
| `main.c` | Main menu, application startup and shared `maxEquipment` definition |
| `common.h` | Shared constants, structures, union and `extern` declaration |
| `input.c` / `input.h` | Validated console input and date/time format checks |
| `equipment.c` / `equipment.h` | Equipment inventory, search and persistence |
| `booking.c` / `booking.h` | Booking conflict prevention, return and booking history |
| `maintenance.c` / `maintenance.h` | Damage reports, safety lock, preventive alerts and repair resolution |
| `reports.c` / `reports.h` | Equipment history and laboratory summary reports |

## C concepts demonstrated

- Arrays: fixed-capacity equipment, booking and maintenance record arrays.
- Functions: separate functions for inventory, booking, maintenance, input validation and reporting.
- Pointers: equipment records are located and updated through structure pointers.
- Structures: `Equipment`, `Booking`, and `MaintenanceRecord`.
- Union: `EquipmentIdentity` stores either a serial number or an asset tag. `identityType` identifies the active member.
- File handling: `FILE *`, `fopen`, `fread`, `fwrite`, and `fclose`.
- Storage classes: explicit `auto`, `register`, `static`, and cross-file `extern`.

The `extern` example: `common.h` declares `extern int maxEquipment;`, `main.c` defines it once, and `equipment.c` uses it.

## Build with GCC

Run:

```sh
make
```

Or compile directly:

```sh
gcc -std=c11 -Wall -Wextra -Wpedantic -O2 main.c input.c equipment.c booking.c maintenance.c reports.c -o LabCare
```

Run on Linux/macOS with `./LabCare`; on Windows run `LabCare.exe`.

## Build with Dev-C++

Create a C console project and add all six `.c` files: `main.c`, `input.c`, `equipment.c`, `booking.c`, `maintenance.c`, and `reports.c`. Keep all `.h` files in the same project folder. Build the whole project; do not compile only `main.c`.

## Automated integration test

Run:

```sh
./tests/run_smoke_test.sh
```

The end-to-end scenario tests booking-conflict prevention, usage-based maintenance alerts, damage safety-locking, maintenance resolution, summary reporting, and reload of saved equipment, booking and maintenance records after restarting the program. Test data is created in a temporary directory and removed after the test.

## Runtime data files

The program creates `equipment.dat`, `bookings.dat`, and `maintenance.dat`. These files are generated at runtime and excluded from Git by `.gitignore`. The binary file format is intended for this C application build, not as a portable interchange format across different compiler or structure layouts.

## Workflow

1. Register equipment and choose its maintenance-use threshold.
2. Create bookings using date format `YYYY-MM-DD` and time format `HH:MM-HH:MM`.
3. Return equipment by booking ID; completed returns increment its usage count.
4. Report damage to activate a safety lock and cancel active bookings for that equipment.
5. Check usage-based maintenance alerts to create preventive maintenance records when thresholds are reached.
6. Resolve open maintenance records; when no open maintenance records remain, the equipment is made available and its usage count is reset.
7. Review equipment history and the laboratory summary.

## Prototype limitations

- This is a console-based educational prototype, not a production asset-control system.
- Dates are format-checked but not validated against a calendar or automatically compared with the current date.
- Booking conflicts are checked for exact equipment/date/time-slot matches. Overlapping but non-identical time slots are not detected; use consistent predefined slots.
- Records are stored in local binary files without user authentication or concurrent multi-user access.
- Usage counts represent completed bookings entered by an operator; they are not collected from sensors.
- The supplied assignment sheet specifies a four-member team. Obtain faculty approval before submitting individually.

## Academic use

Read and understand the implementation, run your own tests, and follow your institution's academic-integrity rules.
