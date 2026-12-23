# Clownfish HoloCubic holder — printable STL set (v4, 3-button)

v4 redesigns the front deck for all three external buttons: Volume- (left), BOOT/feed (centre), Volume+ (right), with raised − ● + symbols and one long retainer plate. It keeps the v3 camera cradle, battery/speaker pockets and shell dimensions. Use v4 if you have all 3 buttons; v3 was the one-button version.

Base footprint: **84 × 96 mm**. Assembled shell height: **42 mm** to the top of the prism tray. With the 50 mm prism seated, total height is about **92 mm**.

## Files

1. `01_bottom_shell.stl` — electronics tray: board standoffs/rails, battery pocket, speaker pocket/grille, microphone cup, camera rails, rear USB-C opening, side vents.
2. `02_top_shell_prism_tray.stl` — top shell with screen recess/retaining rails, 44 × 44 mm optical window, 51.0 × 51.0 mm prism locating pocket, three-button openings (Vol-/BOOT/Vol+) and rear vents.
3. `03_button_retainer.stl` — long clamp plate for all three square external buttons (72 x 16 mm, 8 screws).
4. `04_camera_cradle.stl` — cradle for the documented 8 × 8 × 5.7 mm camera module.
5. `stl-preview.png` — exploded render of the actual STL meshes.
6. `build_holder_stl.py` — parametric generator source.

## Dimensions taken from the seller documentation

- Main board: **40 × 40 mm**, USB-C on one edge.
- Camera module: **8 × 8 × 5.7 mm**; FPC total length **23.01 mm**, neck 6 mm wide.
- Microphone: about **4.5 mm diameter × 1.6 mm high**, 2 mm acoustic hole.
- Screen: 2.8 inch 240 × 320; active area **43.2 × 57.6 mm**. The holder allows a **50 × 69.2 mm** module in a 53 × 71.5 mm recess.
- Prism: **50 × 50 × 50 mm**, in a 51.0 × 51.0 mm pocket (0.5 mm clearance per side) with a 4 mm locating lip.

## Generous pockets where the documents do not give dimensions

The seller pack does not dimension the battery, speaker or external button, so these pockets have clearance rather than being exact mouldings:

- Battery pocket: **33 × 44 mm** clear; recommended battery maximum **32 × 43 × 9 mm** with foam.
- Speaker pocket: **28 × 23 mm** clear; recommended speaker maximum **24 × 16 mm** to clear the corner screw boss, foam-sealed against the front grille.
- Button pockets: **three, each 17.8 × 17.8 mm clear**, centres x=-22.5/0/+22.5 mm, each with a 13.8 × 13.8 mm opening in the top deck and one shared 72 × 16 mm retainer plate (8 × M2 screws). Collision-tested with 16.5 × 16.5 mm button bodies and 12.5 mm caps: zero overlap.
- Board mounting: edge rails plus four standoffs. If the board holes do not line up exactly, use the rails and a small foam pad instead of forcing screws.

Test-fit these three parts before final assembly. Add foam tape where a part is smaller than its pocket.

## Clearance audit (measured from the STL meshes)

- Board pocket: **41.0 mm** clear width for the 40 mm board (0.5 mm per side).
- Prism pocket: **51.0 × 51.0 mm** for the 50 mm cube (0.5 mm per side).
- Screen recess: **53.0 mm** clear width; about **71.7 mm** clear depth at the centreline.
- Camera cradle: **9.4 mm** inner width for the 8 mm module (0.7 mm per side); cradle outer 13.4 × 9 mm in a 14.6 × 9 mm bay between the rails. Module shelf puts the module centre at z=17 mm, aligned with the front aperture centre. Assembled collision checks (cradle/retainer/camera/battery vs both shells) show zero overlap.
- Microphone cup bore: **6.2 mm** for the 4.5 mm microphone; front acoustic hole **3.0 mm**.
- USB-C rear opening: **16 × 10 mm**.
- Shell alignment lip: about **0.7 mm** clearance to the bottom-shell cavity.
- Screw pilots: **2.5 mm** for M3 shell screws; **1.6 mm** for M2 board/button screws. Top-shell M3 clearance holes are 3.4 mm.

## Print settings

- Material: PLA+ or PETG. PETG is safer if the holder may sit in a warm room.
- Layer height: 0.20 mm.
- Walls: 3 perimeters.
- Infill: 15–20% gyroid/grid.
- Bottom shell: print flat, open side up. No supports normally needed; use support only if your printer struggles with the USB-C/camera openings.
- Top shell: print upside down with the prism tray ring on the bed and **supports enabled** — the tray protrudes 4 mm, so the top face sits 4 mm above the bed and needs support under it, as do the screen rails/button pocket.
- Button retainer and camera cradle: print flat.
- Brim: optional for the two shells if corner lift is a problem.

## Assembly

1. Fit the camera module onto the cradle shelf in `04_camera_cradle.stl` (lens forward, front face flush with the cradle front); route its FPC down behind the shelf and through the rear slot with a gentle bend. Drop the cradle between the front rails in the bottom shell, against the low rear stop.
2. Place the microphone in the front-left cup, acoustic hole facing the front pinhole. Add a thin foam ring.
3. Place the speaker in the front-right pocket, foam-sealed against the grille.
4. Place the battery in the right-hand pocket on foam. Do not screw through or crush the pouch.
5. Mount the 40 × 40 mm board on the left standoffs/rails with its USB-C edge toward the rear opening.
6. Route wires through the channels; keep them clear of the screen and prism tray.
7. Fit the screen face-up into the top-shell recess. The 44 × 44 mm window is the black mask for the square clownfish image.
8. Fit the three buttons from below the front deck — Volume- left, BOOT centre, Volume+ right (raised − ● + symbols on the deck) — route each wire through its retainer hole, and clamp all three with `03_button_retainer.stl` using eight small M2 screws.
9. Close the shells with four M3 screws at the corners.
10. Seat the prism in the tray. The tray ledge carries the cube; it should not press hard on the screen. Thin silicone pads can be added at the tray corners.

## Camera FPC reach

The front camera module rear is about **38 mm** from the main board's front edge. The documented FPC is 23.01 mm, but the owner confirmed on 2026-12-22 that his actual ribbon is longer and reaches, so this layout is kept. If your ribbon is only 23 mm, measure before printing the bottom shell.

## Safety note from the seller manual

The seller manual says not to use the device above 45 °C and not to use it while charging. Keep the vents clear, monitor heat during plugged-in face-wake testing, and stop if the battery or board becomes hot.
