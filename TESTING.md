# Simulator test plan

1. Save a backup of the known working R1 version before changes.
2. Compile R1 and R2 separately. Check R2 pin definitions.
3. Confirm R1 moves in the commanded direction and turns correctly for +90 and -90.
4. Inspect encoder travel (commanded vs actual) and gyro turns.
5. Test first box pickup without transfer; inspect IR sensor.
6. Test camera scan on red, blue, black and plain faces.
7. Verify the full box fits within x [-60,60], y [-300,300] at R1 release.
8. Verify coloured face points up using Score tab; preserve last known working roll angle if new logic fails.
9. Confirm R2 receives `BOX_ready` and does not enter Collection Arena.
10. Verify red box lands in red bin and blue box in blue bin.
11. Repeat with additional boxes and record score, violations, time, and position drift.

## Known prior observations
- First red collection and transfer reached a 10-point result after orientation correction.
- A second blue box was reported outside the Transfer Zone when reusing a fixed 650 mm route.
- Earlier return loops wasted time searching and failed to align with subsequent boxes.

## Calibration priorities
- R1 pickup robot-centre offset for each pad.
- Turning sign and gyro accuracy.
- Claw held-box centre relative to tips (205 mm is centre-to-tip distance, not necessarily centre-to-box).
- Face-up servo angle.
- R2 pin map, handoff alignment, and radio protocol.
