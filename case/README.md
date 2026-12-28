# Case

A 3D-printable case for the Seeed Studio XIAO ESP32-C5 with the geediy PCM5102 MK2.0 DAC board: two printed parts and five screws, 74.3 x 27.8 x 58.0 mm.

<p align="center"><img src="../docs/img/case.png" alt="The case closed, and the tray with both boards and the sleeve removed" width="900"></p>

| File | Part |
|---|---|
| `tray.step`, `tray.3mf` | front panel with the board tray |
| `sleeve.step`, `sleeve.3mf` | cover that slides over the tray from the back |

The STEP files are for CAD; both use one coordinate system, so they import in the assembled position. The 3MF files are already turned to their print orientation.

## Parts

**Tray.** The front panel carries every opening: one for both RCA jacks and the 3.5 mm jack, one for the XIAO's USB-C connector, and a 6.5 mm hole for an SMA bulkhead connector. Behind the panel the DAC board lies on four bosses, one under each mounting hole, and the XIAO slides onto two ledges beside it. The XIAO's pin row for the output board faces the DAC board and is open from above for soldering.

**Sleeve.** A box with 1.2 mm walls, open at the front, that slides over the tray from the back.

## What you need

- 5 self-tapping screws, thread 2.9 to 3.0 mm, 6 to 8 mm long, head up to 5.5 mm: four for the DAC board, one through the back of the sleeve (8 mm for that one).
- Optional: a U.FL (MHF1) to SMA bulkhead pigtail with a dual-band antenna ([docs/HARDWARE.md](../docs/HARDWARE.md), "Antenna"). Without it the SMA hole stays open.

## Printing

- Tray: front panel down on the bed. Sleeve: on its back wall, open end up. Neither needs supports.
- 0.4 mm nozzle, 0.2 mm layers. Both parts are thin walls, so the infill setting hardly matters.
- About 31 cm3 of plastic, 38 g in PLA. PETG is tougher for the spring stop behind the XIAO, which bends across the layers.

## Assembly

1. **DAC board.** Set the FMT jumper and the FLT pad first ([docs/HARDWARE.md](../docs/HARDWARE.md)). Slide the board in from the back, between the rails, until the jacks pass through the panel, then fasten it with four screws. Drive them in gently: they cut their own thread in the bosses.
2. **XIAO.** Lower it onto the ledges behind the rails and slide it forward until the USB-C connector sits in the panel and the stop clicks up behind the board.
3. **Wires.** Solder the five wires from the XIAO to the DAC board's header ([wiring](../docs/HARDWARE.md#geediy-pcm5102-mk20-dac-board)). There is 17 mm above the DAC board: straight jumper plugs on the header pins do not fit under the sleeve.
4. **Antenna.** Fit the SMA connector in the panel and plug its pigtail into the XIAO.
5. **Sleeve.** Slide it on from the back and fasten it with one screw through the back wall.

## Dimensions it was drawn for

Measured on one PCM5102 MK2.0 board; a board from another batch may differ.

| | |
|---|---|
| DAC board | 48.4 x 48.4 mm, 1.6 mm thick |
| Mounting holes | 3.2 mm, 3.0 mm from each edge (42.4 mm apart) |
| RCA jack centres | 13.7 and 34.5 mm from the board edge next to the L jack, 6.5 mm above the board |
| 3.5 mm jack centre | midway between the RCA jacks, 2.7 mm above the board |
| Room under the boards | 4.8 mm, for the RCA jacks' solder lugs |
| XIAO ESP32-C5 | 21 x 17.8 mm, 1.0 mm thick |
