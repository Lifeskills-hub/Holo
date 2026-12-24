# Holo holder v9 — print pack

One-piece flat-top top shell, USB-C notch + lintel pocket, sunk prism recess,
plus two screen clamp bars that positively secure the IPS screen.
Base 84 x 96 x 38 mm; 84 mm tall with the 50 x 50 x 50 mm cube seated.
All STLs are already in print orientation. No supports for any part.

Changes from v7: top shell gains six clamp bosses beside the screen recess;
new part `05_screen_clamp_bar.stl` (print 2). Bottom shell, button retainer
and camera cradle are unchanged from v7. Screen is now assumed 3.0 mm thick
(was 2.5 mm), which seats it exactly flush against the recess ledge with no
float gap.

## Files

1. `01_bottom_shell.stl` — print 1, flat, open side up (84 x 96 x 24 mm)
2. `02_top_shell_flat_top.stl` — print 1, upside down, flat deck face on the
   bed (84 x 96 x 22 mm in print orientation)
3. `03_button_retainer.stl` — print 1, flat (70 x 16 x 2.4 mm)
4. `04_camera_cradle.stl` — print 1, flat (13.4 x 9 x 18 mm)
5. `05_screen_clamp_bar.stl` — **print 2**, flat (7.5 x 60 x 1.8 mm)
6. `preview-v9.png` — three-view preview
7. `preview-v9-screen-clamp.png` — underside view of the clamp bars
8. `verification.json` — mesh checks (watertight, bounds, volume, hashes)

## Print settings

- PLA+ or PETG (PETG safer in a warm room; seller manual: do not use above
  45 C or while charging, keep vents clear)
- Layer height 0.20 mm, 3 walls, 15-20% gyroid/grid infill
- Supports: OFF for all five parts. Short internal bridges (recess ledge,
  alignment band, cradle shelf) are designed to bridge; undersides inside
  the shells may be slightly rough, which is normal and hidden.
- Brim: optional on the two shells if corners lift. The top shell's visible
  flat deck is the bed face, so a clean bed gives the best finish; remove
  any brim carefully from that face.

## Screws and extras

- Shell: 4x M3x24 (through deck countersinks into bottom bosses)
- Board: 4x M2x6 into standoffs (standoff spacing assumes 34 x 34 mm —
  UNVERIFIED, check your board holes; if they differ, use the edge rails
  plus a foam pad instead of forcing screws)
- Button retainer: 8x M2x6
- Screen clamp bars: 6x M2x6 (3 per bar, into the top-shell clamp bosses)
- Foam for the clamp bars: **2.5 mm thick** strips, one per bar, stuck to
  the bar face that presses the screen back. The gap between bar top and
  screen back is 2.0 mm, so 2.5 mm foam gives 0.5 mm of compression
  preload; the bars hard-stop on the bosses, so the foam cannot be
  over-compressed. Keep each strip **no wider than 2 mm** and positioned
  under the screen edge only — wider foam would foul the clamp bosses.
- Foam tape: battery pocket, speaker gasket (2 mm), mic cup ring
- Thin silicone pads in the prism recess corners (optional)

## Fit allowances — measure before printing if you can

Documented: board 40 x 40 mm, camera module 8 x 8 x 5.7 mm, mic ~4.5 mm
diameter, screen active area 43.2 x 57.6 mm, cube 50 x 50 x 50 mm
(recess 51.6 x 51.6 mm, 0.8 mm/side, corner reliefs, lead-in chamfer).

Assumed (seller docs do not dimension these):
- Screen module 50 x 69.2 x 3.0 mm in a railed recess with centering ribs
  (0.45 mm/side), top face flush against the recess ledge, clamped from
  below by the two clamp bars overlapping each long edge by 2 mm
- Battery max 32 x 43 x 9 mm in a 33 x 44 mm pocket
- Speaker max 22 x 16 mm front-aligned with a 2 mm foam gasket to the
  grille. A 24 mm-wide speaker will hit the corner boss — do not force it.
- Buttons: body max 16.5 x 16.5 mm, cap max 12.5 mm, body height 7 mm
  cavity under the deck, clamped by the retainer
- USB-C plug housing up to 15 x 8 mm (straight plug only; right-angle
  plugs will not fit). Housing front stops 2 mm from the board edge.

## Assembly

1. Camera module onto the cradle shelf, lens forward, front flush with the
   cradle front; FPC down behind the shelf through the rear slot. Drop the
   cradle between the front rails against the rear stop.
2. Mic into the front-left cup with a foam ring, acoustic hole to the
   teardrop pinhole. Speaker into the front-right pocket, foam-sealed
   toward the grille. Battery in the right pocket on foam; do not crush it.
3. Board on the left standoffs/rails, USB-C edge to the rear. Check the
   plug seats fully in the rear pocket before closing the shells.
4. Screen face-up into the top-shell recess, seated flush against the
   ledge. Stick a 2.5 mm foam strip (max 2 mm wide) onto each clamp bar,
   lay the bars over the screen's long edges foam-side down, and fit
   6x M2x6 into the clamp bosses. The bars hard-stop on the bosses; snug
   is enough, do not overtighten into the screen.
5. Buttons from below the front deck (Vol- left, BOOT centre, Vol+ right,
   engraved symbols on the deck), wires through the retainer holes, clamp
   with the retainer and 8x M2x6.
6. Route all wires clear of the split line, lower the top shell (alignment
   band inserts into the bottom cavity; the rear lintel tab closes the top
   of the USB notch), and fit 4x M3x24.
7. Seat the cube in the recess. It should drop in with the lead-in chamfer
   and rest on the ledge, not press on the screen.

## Verification done before delivery

- Boolean collision checks (23 pairs): 3.0 mm screen vs top shell
  (rails/ribs/ledge/bosses), bottom, clamp bars, foam strips, button
  caps/bodies, board, battery, retainer; clamp bars vs top/bottom/
  retainer/button bodies/board/battery; foam vs top/bars; cube in recess;
  button bodies vs pockets/retainer; retainer vs shells; shells assembled
  — all zero overlap.
- Each STL: single component, watertight, consistent winding.
- Bottom shell, button retainer and camera cradle are byte-identical to
  the v7 pack; only the top shell changed (clamp bosses) plus the new
  clamp bar part.
- Not yet done: test print, real module fit (screen footprint, board hole
  spacing, battery/speaker/button sizes all assumed), cable lengths,
  right-angle USB plugs, heat test.
