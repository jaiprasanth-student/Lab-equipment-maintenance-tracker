#!/bin/sh
set -eu
ROOT=$(CDPATH= cd -- "$(dirname -- "$0")/.." && pwd)
TMP=$(mktemp -d)
trap 'rm -rf "$TMP"' EXIT HUP INT TERM

make -C "$ROOT" clean all >/dev/null
(
  cd "$TMP"
  "$ROOT/LabCare" < "$ROOT/tests/integration_scenario.in" > first_run.txt
  grep -q "Booking conflict: this equipment is already reserved for that slot." first_run.txt
  grep -q "Preventive maintenance alerts created: 1" first_run.txt
  grep -q "Damage report recorded. Equipment safety lock is now active." first_run.txt
  grep -q "marked as RESOLVED" first_run.txt
  grep -q "LABCARE SUMMARY REPORT" first_run.txt
  printf '2\n14\n' | "$ROOT/LabCare" > restart_run.txt
  grep -q "Equipment records loaded: 2" restart_run.txt
  grep -q "Booking records loaded: 3" restart_run.txt
  grep -q "Maintenance records loaded: 2" restart_run.txt
)
printf '%s\n' 'PASS: build, booking-conflict, usage-alert, damage lock, maintenance resolution, summary report, and restart persistence.'
