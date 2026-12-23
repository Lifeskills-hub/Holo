#!/usr/bin/env python3
"""
Clownfish HoloCubic holder STL generator.

Documented dimensions used:
- Main board: 40 x 40 mm, USB-C on one edge (seller board drawing/photo).
- Camera module: 8 x 8 x 5.7 mm, FPC total length 23.01 mm (seller camera drawing).
- Microphone: approx. 4.5 mm diameter x 1.6 mm high, 2 mm acoustic hole
  (seller microphone specification image).
- Screen: 2.8 inch 240x320, active area 43.2 x 57.6 mm; module allowance
  50 x 69.2 mm from the compiled seller-document summary.
- Prism: user's 50 x 50 x 50 mm cube.

The seller documents do not dimension the battery, speaker or external
button. Those pockets are intentionally generous:
- Battery pocket: 33 x 44 x 12 mm clear.
- Speaker pocket: 33 x 23 x 14 mm clear.
- Three button pockets at x=-22.5/0/+22.5 (Volume-/BOOT/Volume+), each
  17.8 x 17.8 mm, with 13.8 x 13.8 mm top openings.

Coordinate system: x = width, y = depth (front -48, rear +48), z = height.
All units are millimetres.
"""
from pathlib import Path
import math
import trimesh
from shapely.geometry import box as shapely_box

OUT = Path(__file__).resolve().parent
BASE_W, BASE_D = 84.0, 96.0
BOTTOM_H = 24.0
TOP_Z0, TOP_Z1 = 24.0, 38.0
TRAY_Z1 = 42.0
PRISM_CY = 8.0


def box(cx, cy, cz, sx, sy, sz):
    m = trimesh.creation.box(extents=[sx, sy, sz])
    m.apply_translation([cx, cy, cz])
    return m


def rounded_box(cx, cy, z0, z1, sx, sy, r):
    poly = shapely_box(-sx / 2 + r, -sy / 2 + r, sx / 2 - r, sy / 2 - r).buffer(
        r, resolution=12, join_style=1
    )
    m = trimesh.creation.extrude_polygon(poly, height=z1 - z0)
    m.apply_translation([cx, cy, z0])
    return m


def cyl(cx, cy, cz, r, h, axis="z", sections=40):
    m = trimesh.creation.cylinder(radius=r, height=h, sections=sections)
    if axis == "y":
        m.apply_transform(trimesh.transformations.rotation_matrix(math.pi / 2, [1, 0, 0]))
    elif axis == "x":
        m.apply_transform(trimesh.transformations.rotation_matrix(math.pi / 2, [0, 1, 0]))
    m.apply_translation([cx, cy, cz])
    return m


def union(meshes):
    meshes = [m for m in meshes if m is not None and len(m.faces)]
    return trimesh.boolean.union(meshes, engine="manifold")


def difference(base, cutters):
    cutters = [m for m in cutters if m is not None and len(m.faces)]
    return trimesh.boolean.difference([base] + cutters, engine="manifold")


def frame(cx, cy, cz, outer_x, outer_y, inner_x, inner_y, sz):
    return difference(
        box(cx, cy, cz, outer_x, outer_y, sz),
        [box(cx, cy, cz, inner_x, inner_y, sz + 2)],
    )


def bottom_shell():
    shell = rounded_box(0, 0, 0, BOTTOM_H, BASE_W, BASE_D, 10)
    # Open-top hollow interior: 3 mm walls/floor.
    shell = difference(shell, [rounded_box(0, 0, 3, BOTTOM_H + 2, 78, 90, 8)])

    additions = []

    # Corner screw bosses for M3 screws into the top shell.
    for x in (-37, 37):
        for y in (-43, 43):
            additions.append(cyl(x, y, 13.5, 3.4, 21))

    # Board pocket: board centre (-17, 19), 40 x 40 mm, USB edge to rear.
    # Four standoffs; board underside sits at z=10.
    for x in (-34, 0):
        for y in (2, 36):
            additions.append(cyl(x, y, 6.5, 3.2, 7))
    # Low edge rails (rear left open for USB-C).
    additions += [
        box(-38.5, 19, 6, 2, 42, 6),     # left rail: 41 mm clear width
        box(4.5, 19, 6, 2, 42, 6),       # right rail
        box(-17, -2.5, 6, 44, 2, 6),     # front rail
    ]

    # Battery pocket walls/ribs: clear pocket x 6..40, y -8..40.
    additions += [
        box(5, 16, 7, 2, 50, 8),         # divider from board
        box(23, -9, 7, 36, 2, 8),        # front wall
        box(23, 37, 7, 36, 2, 8),        # rear wall (corner boss clearance)
        # No cross-ribs over the pocket: they would block dropping the
        # battery in from above. Foam tape on the pocket floor/walls
        # stops it rattling instead.
    ]

    # Speaker pocket: clear x 6..40, y -42..-20, foam-sealed to front grille.
    additions += [
        box(10, -33, 9, 2, 24, 12),  # divider clear of camera cradle
        box(23, -21, 9, 36, 2, 12),
        # No top retaining rib: it would block dropping the speaker in.
    ]

    # Microphone cup behind the front-left pinhole.
    additions.append(cyl(-30, -43, 10, 4.2, 6, axis="y"))

    # Camera cradle rails behind the front aperture. The separate cradle
    # (13.4 mm wide, 9 mm deep) drops between these rails: inner faces at
    # x = +/-7.3 (14.6 mm clear), bay from the front inner wall (y=-45)
    # to the low rear stop (y=-36), exactly the cradle depth.
    additions += [
        box(-8.3, -40.5, 12, 2, 9, 18),
        box(8.3, -40.5, 12, 2, 9, 18),
        box(0, -35.5, 6, 18, 1, 6),      # rear stop, top at z=9
    ]

    # Cable-management posts.
    for x, y in [(-30, -18), (-8, -18), (12, -14), (-30, 43)]:
        additions.append(cyl(x, y, 6, 2.2, 6))

    shell = union([shell] + additions)

    cutters = []
    # Screw-boss pilot holes.
    for x in (-37, 37):
        for y in (-43, 43):
            cutters.append(cyl(x, y, 15, 1.25, 24))  # M3 pilot, 2.5 mm
    # Board standoff pilot holes (M2 self-tapping / machine screws).
    for x in (-34, 0):
        for y in (2, 36):
            cutters.append(cyl(x, y, 9, 0.8, 8))  # M2 pilot, 1.6 mm

    # Front camera aperture, mic hole and speaker grille.
    cutters.append(cyl(0, -48, 17, 4.1, 10, axis="y", sections=48))
    cutters.append(cyl(-30, -48, 10, 1.5, 10, axis="y", sections=32))
    cutters.append(cyl(-30, -43, 10, 3.1, 8, axis="y", sections=40))  # mic cup bore, 6.2 mm
    for i in range(7):
        x = 11 + i * 4
        cutters.append(box(x, -48, 11, 2.6, 10, 13))

    # Rear USB-C opening aligned with the board centre x=-17.
    cutters.append(box(-17, 48, 13, 16, 10, 10))

    # Right-side ventilation slots.
    for i in range(5):
        y = -18 + i * 11
        cutters.append(box(42, y, 9, 10, 6, 2.6))

    # Rubber-foot recesses.
    for x in (-31, 31):
        for y in (-37, 37):
            cutters.append(cyl(x, y, 0.6, 6, 1.4, sections=40))

    return difference(shell, cutters)


def top_shell():
    shell = rounded_box(0, 0, TOP_Z0, TOP_Z1, BASE_W, BASE_D, 10)
    # Hollow underside, leaving a 3 mm top plate (z 35..38).
    shell = difference(shell, [rounded_box(0, 0, TOP_Z0 - 2, 35, 78, 90, 8)])

    additions = []
    # Prism locating tray: 59 x 59 outer, 51.0 x 51.0 pocket, z 38..42.
    additions.append(frame(0, PRISM_CY, 40, 59, 59, 51.0, 51.0, 4))
    # Add separate thin silicone pads in the tray corners if desired.

    # Screen retaining rails under the top plate. Screen allowance 50 x 69.2,
    # centred at (0, 8); rails leave a 53 x 71.5 recess.
    additions += [
        box(-27.5, PRISM_CY, 33.5, 2, 71.5, 3),
        box(27.5, PRISM_CY, 33.5, 2, 71.5, 3),
        # Front rail segments sit in the gaps between the three button
        # pockets (x=+/-12) so they cannot intrude into any pocket;
        # rear rails split for the FPC exit slot.
        box(-11.25, PRISM_CY - 36.75, 33.5, 4.5, 2, 3),
        box(11.25, PRISM_CY - 36.75, 33.5, 4.5, 2, 3),
        box(-18, PRISM_CY + 36.75, 33.5, 20, 2, 3),
        box(18, PRISM_CY + 36.75, 33.5, 20, 2, 3),
    ]
    # No spring tabs intruding into the screen recess; use foam tape on the
    # module back if it needs clamping.

    # Three button pockets under the front deck, centres x=-22.5/0/+22.5
    # (Volume- / BOOT-feed / Volume+), each 17.8 x 17.8 mm clear.
    # Outer walls at x=+/-32.4; solid dividers fill the 4.7 mm gaps
    # between pockets. One long retainer plate clamps all three modules.
    additions += [
        box(-32.4, -36.2, 34, 2, 17.8, 4),  # left outer wall
        box(32.4, -36.2, 34, 2, 17.8, 4),   # right outer wall
        box(-11.25, -36.2, 34, 4.7, 17.8, 4),  # divider Vol- / BOOT
        box(11.25, -36.2, 34, 4.7, 17.8, 4),   # divider BOOT / Vol+
        box(0, -45.6, 34, 66.8, 1, 4),      # front wall
        box(0, -27.2, 34, 66.8, 1, 4),      # rear wall, clear of screen
    ]
    # Raised symbols on the front deck strip: minus (left), dot (centre
    # BOOT), plus (right). Deck top is z=38 outside the prism tray.
    additions += [
        box(-22.5, -45.4, 38.3, 7, 1.8, 0.6),          # minus
        cyl(0, -45.4, 38.3, 2.2, 0.6),               # BOOT dot
        box(22.5, -45.4, 38.3, 7, 1.8, 0.6),           # plus horizontal
        box(22.5, -45.4, 38.3, 1.8, 4.4, 0.6),         # plus vertical
    ]
    # Button-retainer screw bosses under the deck (8 screws).
    for x in (-33.5, -11.25, 11.25, 33.5):
        for y in (-41.7, -30.7):
            additions.append(cyl(x, y, 30, 2.6, 4))

    # Alignment lip segments that drop into the bottom shell, avoiding the
    # four corner screw bosses.
    additions += [
        box(0, -43.3, 23, 60, 2, 2.4),
        box(0, 43.3, 23, 60, 2, 2.4),
        box(-37.3, 0, 23, 2, 68, 2.4),
        box(37.3, 0, 23, 2, 68, 2.4),
    ]

    shell = union([shell] + additions)

    cutters = []
    # Optical window through the top plate: 44 x 44 mm black-mask opening.
    # The prism tray ledge, not the screen, carries the cube.
    cutters.append(box(0, PRISM_CY, 38, 44, 44, 8))
    # Three button cap openings.
    for x in (-22.5, 0, 22.5):
        cutters.append(box(x, -36.2, 38, 13.8, 13.8, 8))
    for x in (-33.5, -11.25, 11.25, 33.5):
        for y in (-41.7, -30.7):
            cutters.append(cyl(x, y, 29, 0.8, 6))  # M2 pilot, 1.6 mm
    # Corner screw clearance holes + countersinks.
    for x in (-37, 37):
        for y in (-43, 43):
            cutters.append(cyl(x, y, 31, 1.7, 18))
            cutters.append(cyl(x, y, 37.4, 2.7, 2.2))
    # Rear top ventilation slots.
    for i in range(6):
        x = -25 + i * 10
        cutters.append(box(x, 42, 38, 5, 7, 8))

    return difference(shell, cutters)


def button_retainer():
    # One long clamp plate for all three buttons: 72 x 16 mm, wire holes
    # under each button centre, 8 screw holes matching the top-shell
    # bosses at x=-33.5/-11.25/+11.25/+33.5, y=+/-5.5 around centre -36.2.
    plate = rounded_box(0, 0, 0, 2.4, 72, 16, 3)
    cutters = [box(x, 0, 1.2, 11, 11, 5) for x in (-22.5, 0, 22.5)]
    for x in (-33.5, -11.25, 11.25, 33.5):
        for y in (-5.5, 5.5):
            cutters.append(cyl(x, y, 1.2, 1.25, 5))
    return difference(plate, cutters)


def camera_cradle():
    # Cradle for the documented 8 x 8 x 5.7 mm camera module, printed flat.
    # Local z=0 sits on the bottom-shell floor (shell z=3). The module shelf
    # top is local z=10 (shell z=13), so the 8 mm module centre is shell
    # z=17, exactly the front aperture centre. Depth 9 mm (y -4.5..4.5)
    # fits the shell bay y -45..-36 with the module front flush at y=-45.
    base = box(0, 0, 1.5, 13.4, 9, 3)
    cheeks = [
        box(-5.7, 0, 9, 2, 9, 18),        # inner faces x=+/-4.7 (9.4 clear)
        box(5.7, 0, 9, 2, 9, 18),
        box(0, 3.5, 9, 13.4, 2, 18),      # rear stop, inner face y=2.5
        box(0, -2, 8.5, 9.4, 5, 3),       # module shelf, top z=10
    ]
    cradle = union([base] + cheeks)
    cutters = [
        # FPC exit slot through the rear stop, below the module, so the
        # ribbon can bend down behind the shelf (shelf rear edge y=0.5,
        # rear-stop inner face y=2.5: a 2 mm bend gap).
        box(0, 3.5, 7, 7, 4, 6),
    ]
    return difference(cradle, cutters)


def save(mesh, filename):
    mesh.remove_unreferenced_vertices()
    path = OUT / filename
    mesh.export(path)
    print(
        f"{filename}: bounds={mesh.bounds.tolist()} "
        f"watertight={mesh.is_watertight} winding={mesh.is_winding_consistent} "
        f"volume={mesh.volume:.1f} faces={len(mesh.faces)}"
    )
    return path


def main():
    save(bottom_shell(), "01_bottom_shell.stl")
    save(top_shell(), "02_top_shell_prism_tray.stl")
    save(button_retainer(), "03_button_retainer.stl")
    save(camera_cradle(), "04_camera_cradle.stl")


if __name__ == "__main__":
    main()
