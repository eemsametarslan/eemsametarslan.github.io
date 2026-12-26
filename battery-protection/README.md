# 4S Battery Input Protection
Design and simulation by Samet Arslan. Not a BMS and not a validated production design.

- `assets/`: supplied EasyEDA screenshots, original final surge screenshot and plots generated from user-provided exported waveform data.
- `design/`: original Gerber ZIP, BOM and SVG drawings, renamed for reliable download links. No EasyEDA editable JSON files were supplied.
- `simulation/`: original LTspice ASC, PLT and text exports for three operating cases. Normal measurements are copied from the original log with local personal paths removed. Reverse and surge measurement text files are transcriptions of the supplied screenshots.
- `data/`: normalized BOM, measurement CSV, browser chart data (min/max sampling of the original waveform exports). See data-notes.txt for column definitions.
- `docs/`: preliminary technical datasheet.

The 5 A fuse is represented by a fixed resistor in the model, not a fuse clearing model. The MOSFET in the LTspice model is IRF7406, not the physical FQB47P06. TVS/Zener behavior is approximated by static diode models. Source impedance and capacitor ESR are assumed. The Gerber outline is open (~0.127 mm), and the C24 footprint/3D model mismatch requires review. The two-layer Gerber contains no bottom ground plane. No manufacturing-ready claim.
