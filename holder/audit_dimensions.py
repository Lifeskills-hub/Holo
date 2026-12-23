#!/usr/bin/env python3
"""Measure clear spans in the generated STL meshes by point containment."""
from pathlib import Path
import numpy as np
import trimesh

ROOT = Path(__file__).resolve().parent


def load(name):
    return trimesh.load(ROOT / name, force="mesh")


def clear_span(mesh, axis, fixed, start, end, step=0.05):
    """Largest contiguous empty span along a line through the mesh."""
    vals = np.arange(start, end + step / 2, step)
    pts = np.zeros((len(vals), 3))
    pts[:, axis] = vals
    for ax, value in fixed.items():
        pts[:, ax] = value
    inside = mesh.contains(pts)
    best = (0, None, None)
    run_start = None
    for i, hit in enumerate(inside):
        if not hit and run_start is None:
            run_start = i
        if (hit or i == len(vals) - 1) and run_start is not None:
            run_end = i - 1 if hit else i
            length = vals[run_end] - vals[run_start]
            if length > best[0]:
                best = (length, vals[run_start], vals[run_end])
            run_start = None
    return best


def main():
    bottom = load("01_bottom_shell.stl")
    top = load("02_top_shell_prism_tray.stl")
    retainer = load("03_button_retainer.stl")
    cradle = load("04_camera_cradle.stl")

    checks = [
        ("Board pocket width (bottom, z=6, y=22)",
         clear_span(bottom, 0, {1: 22, 2: 6}, -42, 10)),
        ("Board pocket depth (bottom, z=6, x=-17)",
         clear_span(bottom, 1, {0: -17, 2: 6}, -10, 46)),
        ("Battery pocket width (bottom, z=6, y=16)",
         clear_span(bottom, 0, {1: 16, 2: 6}, 0, 42)),
        ("Battery pocket depth (bottom, z=6, x=23)",
         clear_span(bottom, 1, {0: 23, 2: 6}, -20, 46)),
        ("Speaker pocket width (bottom, z=11, y=-31)",
         clear_span(bottom, 0, {1: -33, 2: 11}, 0, 42)),
        ("Speaker pocket depth (bottom, z=11, x=23)",
         clear_span(bottom, 1, {0: 23, 2: 11}, -48, -10)),
        ("Prism pocket width (top, z=40, y=8)",
         clear_span(top, 0, {1: 8, 2: 40}, -35, 35)),
        ("Prism pocket depth (top, z=40, x=0)",
         clear_span(top, 1, {0: 0, 2: 40}, -28, 44)),
        ("Screen recess width (top, z=33.5, y=8)",
         clear_span(top, 0, {1: 8, 2: 33.5}, -35, 35)),
        ("Screen recess depth (top, z=33.5, x=0)",
         clear_span(top, 1, {0: 0, 2: 33.5}, -35, 50)),
        ("Vol- pocket width (top, z=34)",
         clear_span(top, 0, {1: -35.8, 2: 34}, -40, -11)),
        ("BOOT pocket width (top, z=34)",
         clear_span(top, 0, {1: -35.8, 2: 34}, -12, 12)),
        ("Vol+ pocket width (top, z=34)",
         clear_span(top, 0, {1: -35.8, 2: 34}, 11, 40)),
        ("Vol- top opening width (top, z=37)",
         clear_span(top, 0, {1: -35.8, 2: 37}, -40, -11)),
        ("BOOT top opening width (top, z=37)",
         clear_span(top, 0, {1: -35.8, 2: 37}, -12, 12)),
        ("Vol+ top opening width (top, z=37)",
         clear_span(top, 0, {1: -35.8, 2: 37}, 11, 40)),
        ("Camera cradle inner width (z=7, y=0)",
         clear_span(cradle, 0, {1: 0, 2: 7}, -8, 8)),
        ("Retainer centre hole width (z=1.2, y=0)",
         clear_span(retainer, 0, {1: 0, 2: 1.2}, -14, 14)),
    ]
    for name, (length, a, b) in checks:
        print(f"{name}: {length:.2f} mm clear ({a:.2f} to {b:.2f})")

    for name, mesh in [
        ("bottom", bottom), ("top", top),
        ("retainer", retainer), ("cradle", cradle),
    ]:
        print(
            f"{name}: extents={mesh.extents.round(2).tolist()} "
            f"watertight={mesh.is_watertight} winding={mesh.is_winding_consistent}"
        )


if __name__ == "__main__":
    main()
