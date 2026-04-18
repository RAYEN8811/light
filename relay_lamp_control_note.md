# 8-Switch / 8-Lamp Arduino Relay Note

## Goal
- 8 switches control 8 corresponding lamps.
- When one switch is pressed, its matching lamp stays active for 5 seconds.
- For the first 3 seconds, all 8 lamps run a light-play effect.
- After that, only the selected lamp stays on for the remaining 2 seconds.

## Important Power Note
- The lamps work with 220 VAC mains electricity.
- Keep the Arduino on the low-voltage side only.
- Do not connect 220 VAC directly to Arduino pins.
- Use an opto-isolated relay board or a properly rated relay module.
- Each lamp should be wired through the relay COM and NO terminals.

## Sketch File
- The code is now in [relay_lamp_control.ino](relay_lamp_control.ino).
- The first 3 seconds use a more theatrical light show with mirrored sweeps, paired flashes, and a rising burst.
- The last 2 seconds keep only the selected lamp on.

## Wiring Summary
- Switches: one side to Arduino input, other side to GND.
- Use `INPUT_PULLUP` in code.
- Relays: active LOW assumed in the sketch.
- Mains live line goes through relay COM -> NO -> lamp.
- Neutral goes directly to each lamp.

## Safety
- Use an enclosure.
- Add a fuse appropriate for the load.
- Keep low-voltage wiring separated from mains wiring.
- If you are not experienced with 220 VAC, have a qualified electrician review the wiring.
