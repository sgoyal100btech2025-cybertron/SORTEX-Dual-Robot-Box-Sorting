# Architecture

## R1
Start -> move to next pad -> pickup -> scan -> BLACK: release at pad; RED/BLUE: move toward Transfer Zone -> release -> back away -> Serial2 `BOX_ready` -> next box.

## R2
Wait for `BOX_ready` -> move toward transfer pickup -> pickup -> scan -> red bin or blue bin -> return -> wait.

## Hardware
Four PWM motors, four encoder A/B pairs, HC-SR04, 16x12 colour vision, MPU-6050 gyro, claw IR, three servos, Serial2 radio.

## Coordinate model
Heading 0 degrees = +X, +90 = +Y, -90 = -Y, 180 = -X. Position is estimated from average encoder distance; gyro magnitude is integrated for turns. This model needs calibration and can drift.

## Safety assumptions
R1 should stay in Collection Arena, R2 in Sorting Arena. Code currently lacks a robust boundary sensor/geofence; test cautiously. Do not treat a successful movement command as proof of a correct box release.
