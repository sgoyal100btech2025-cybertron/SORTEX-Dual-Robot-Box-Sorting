# SORTEX Dual-Robot Box Sorting

![SORTEX arena concept](assets/arena-overview.png)

## Robot workflow

![Collector-to-sorter workflow](assets/robot-workflow.png)

> These images are illustrative concepts, not simulator screenshots or evidence of tested performance.



Arduino-style controllers for a two-robot box sorting challenge. **Experimental simulator code, not a verified scoring solution.**

## Project overview
- **R1 (collector):** navigate to seven box pads, pick up boxes, classify black/red/blue, return black to pads, and deliver red/blue to the Transfer Zone.
- **R2 (sorter):** receive `BOX_ready` over Serial2, pick up transferred boxes, and deliver them to the red or blue bin.
- Challenge run: **120 seconds**.

## Repository layout
- `src/R1/collector.cpp`: standalone R1 sketch.
- `src/R2/sorter.cpp`: standalone R2 sketch.
- `docs/ARENA.md`: dimensions and coordinates.
- `docs/ARCHITECTURE.md`: control logic and communication.
- `docs/TESTING.md`: stepwise simulation checklist and known limitations.
- `tests/score-log-template.csv`: record run results.
- `assets/`: optional screenshots (no images included).

## Getting started
1. Open SORTEX playground and locate the R1 and R2 **Main code** editors.
2. Copy the entire R1 sketch into R1 and the entire R2 sketch into R2.
3. Verify R2 pin mappings against its own **Pins** tab. The current R2 file assumes the R1 pin assignments.
4. Click **Build & Run**, observe the **From above** view and **Score** tab.
5. First verify movement direction, pickup, transfer placement, and face-up orientation before attempting all seven boxes.

## Known limitations
- The supplied navigation uses encoder/gyro **dead reckoning**, which accumulates position error.
- The pickup waypoints and claw offsets are geometric estimates and may not line up in the simulator.
- A detected coloured face is **not proof** it will face upward after release.
- Robot boundary and collision avoidance are not fully verified.
- Radio notifications do not establish a complete acknowledgement handshake.
- R2 starter pin mappings were not supplied and require verification.
- The earlier user-tested R1 achieved **10 points** in one run; these new sketches have **not** been validated to match or exceed that score.

## Status
Prototype / needs simulator calibration. Do not describe this as a maximum-score or competition-validated implementation.

## Credits
Project implementation and experiments: Shubham. Documentation and prototype organization assisted by Microsoft Copilot.

## License
No open-source license has been selected. Add a LICENSE file only after deciding the terms under which others may reuse the code.

## C++ source files
The `.cpp` files use Arduino APIs and must be built in an Arduino-compatible environment. For SORTEX playground, copy their content into the respective Main code editors.

## Image credits
Visual in this file was generated with Microsoft Copilot.
