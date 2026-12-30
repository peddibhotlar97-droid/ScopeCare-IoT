"""ScopeCare rounded box (shape B). All sizes in mm.

EVERY component size below is an ESTIMATE. Measure the real parts, edit the
numbers, then run:  pip install manifold3d numpy matplotlib && python make_box.py
"""
import pathlib
import struct

import numpy as np
from manifold3d import CrossSection, JoinType, Manifold

OUT = pathlib.Path(__file__).parent

# --- estimated component sizes: replace with measurements ---
BOARD = (52.0, 26.0)          # Heltec board, length x width
BOARD_Z = 4.0                 # height of the ledges under the board
BOARD_H = 14.0                # board with parts and pins
HOLDER = (77.0, 21.0, 20.0)   # 18650 battery holder
SCREEN = (24.0, 13.0)         # window over the OLED screen
LED_D, ANTENNA_D = 5.2, 6.8

# --- box ---
IN_L, IN_W, IN_H, IN_R = 83.0, 95.0, 24.0, 21.5   # width, height, depth, corner
WALL, FLOOR, LID_T, FIT = 2.5, 2.5, 2.5, 0.3
LIP_T, LIP_H = 1.6, 3.0

BOARD_AT = (-40.0 + BOARD[0] / 2, 13.0)      # left, so USB reaches the wall
HOLDER_AT = (0.0, -26.0)
NOTCH_X, NOTCH_W, NOTCH_D = (-8.0, 0.0, 8.0), 4.5, 7.0      # sensor wires, bottom edge
LED_AT = [(-14.0, -8.0), (0.0, -8.0), (14.0, -8.0)]        # row under the screen


def rounded(length, width, radius):
    core = CrossSection.square((length - 2 * radius, width - 2 * radius), True)
    return core.offset(radius, JoinType.Round, 2.0, 96)


def slab(shape, z, height):
    return shape.extrude(height).translate((0, 0, z))


def block(cx, cy, z, sx, sy, sz):
    return Manifold.cube((sx, sy, sz)).translate((cx - sx / 2, cy - sy / 2, z))


outer = rounded(IN_L + 2 * WALL, IN_W + 2 * WALL, IN_R + WALL)
inner = rounded(IN_L, IN_W, IN_R)
RIM = FLOOR + IN_H

base = slab(outer, 0, RIM) - slab(inner, FLOOR, IN_H + 1)
for dx in (-1, 1):                               # ledges under the board corners
    for dy in (-1, 1):
        base += block(BOARD_AT[0] + dx * (BOARD[0] / 2 - 3), BOARD_AT[1] + dy * (BOARD[1] / 2 - 3),
                      FLOOR, 5, 5, BOARD_Z)
for x in (-22, 22):                              # ribs that locate the battery holder
    for side in (-1, 1):
        base += block(x, HOLDER_AT[1] + side * (HOLDER[1] / 2 + 1.1), FLOOR, 8, 1.6, 5)
base += block(28, 0, FLOOR, 20, 4, 6) - block(28, 0, FLOOR - 0.1, 12, 5, 3.6)   # cable-tie bridge

usb_w, usb_h = 13.0, 8.0
base -= block(-IN_L / 2 - WALL / 2, BOARD_AT[1], FLOOR + BOARD_Z - 1, WALL + 2, usb_w, usb_h)
base -= (Manifold.cylinder(WALL + 2, ANTENNA_D / 2, ANTENNA_D / 2, 64)
         .rotate((0, 90, 0)).translate((IN_L / 2 - 1, 13, FLOOR + 12)))
for x in NOTCH_X:
    base -= block(x, -IN_W / 2 - WALL / 2, RIM - NOTCH_D, NOTCH_W, WALL + 2, NOTCH_D + 1)
for y in (-22, 22):                              # shallow seats for removable pads
    base -= block(0, y, -0.1, 44, 16, 0.9)

lip = rounded(IN_L - 2 * FIT, IN_W - 2 * FIT, IN_R - FIT) - rounded(
    IN_L - 2 * (FIT + LIP_T), IN_W - 2 * (FIT + LIP_T), IN_R - FIT - LIP_T)
lid = slab(outer, RIM, LID_T) + slab(lip, RIM - LIP_H, LIP_H)
for x in NOTCH_X:
    lid -= block(x, -IN_W / 2 + 2, RIM - LIP_H - 0.1, NOTCH_W + 1, 6, LIP_H + 0.1)
lid -= block(*BOARD_AT, RIM - 1, *SCREEN, LID_T + 2)
for x, y in LED_AT:
    lid -= Manifold.cylinder(LID_T + 2, LED_D / 2, LED_D / 2, 48).translate((x, y, RIM - 1))

# stand-ins for the real parts, used only to check that nothing collides
board = block(*BOARD_AT, FLOOR + BOARD_Z, BOARD[0], BOARD[1], BOARD_H)
holder = block(*HOLDER_AT, FLOOR, *HOLDER)


def triangles(solid):
    mesh = solid.to_mesh()
    return np.asarray(mesh.vert_properties)[:, :3][np.asarray(mesh.tri_verts)]


def save_stl(solid, path):
    tris = triangles(solid)
    with open(path, "wb") as f:
        f.write(b"ScopeCare draft, mm".ljust(80, b" ") + struct.pack("<I", len(tris)))
        for t in tris:
            n = np.cross(t[1] - t[0], t[2] - t[0])
            n = n / (np.linalg.norm(n) or 1)
            f.write(struct.pack("<12fH", *n, *t.reshape(9), 0))


def render(parts, w=700, h=700, scale=5.6):
    """Small depth-buffer renderer, so hidden surfaces are drawn correctly."""
    a, e = np.radians(18), np.radians(55)
    right = np.array([np.cos(a), np.sin(a), 0])
    fwd = np.array([-np.sin(a) * np.cos(e), np.cos(a) * np.cos(e), -np.sin(e)])
    up = np.cross(right, fwd)
    light = np.array([0.3, -0.5, 0.8]) / np.linalg.norm([0.3, -0.5, 0.8])
    img, depth = np.ones((h, w, 3)), np.full((h, w), np.inf)
    for solid, colour in parts:
        rgb = np.array([int(colour[i:i + 2], 16) / 255 for i in (1, 3, 5)])
        for t in triangles(solid):
            n = np.cross(t[1] - t[0], t[2] - t[0])
            n = n / (np.linalg.norm(n) or 1)
            shade = rgb * (0.55 + 0.45 * abs(n @ light))
            q = t - (0, 0, 14)
            x, y, z = w / 2 + scale * (q @ right), h / 2 - scale * (q @ up), q @ fwd
            area = (x[1] - x[0]) * (y[2] - y[0]) - (x[2] - x[0]) * (y[1] - y[0])
            if abs(area) < 1e-9:
                continue
            x0, x1 = max(int(x.min()), 0), min(int(x.max()) + 2, w)
            y0, y1 = max(int(y.min()), 0), min(int(y.max()) + 2, h)
            px, py = np.meshgrid(np.arange(x0, x1) + 0.5, np.arange(y0, y1) + 0.5)
            b1 = ((px - x[0]) * (y[2] - y[0]) - (x[2] - x[0]) * (py - y[0])) / area
            b2 = ((x[1] - x[0]) * (py - y[0]) - (px - x[0]) * (y[1] - y[0])) / area
            d = z[0] + b1 * (z[1] - z[0]) + b2 * (z[2] - z[0])
            hit = (b1 >= -1e-6) & (b2 >= -1e-6) & (b1 + b2 <= 1 + 1e-6) & (d < depth[y0:y1, x0:x1])
            depth[y0:y1, x0:x1][hit] = d[hit]
            img[y0:y1, x0:x1][hit] = shade
    return img


def picture(path):
    import matplotlib
    matplotlib.use("Agg")
    import matplotlib.pyplot as plt

    views = [("Base, with board and battery stand-ins",
              render([(base, "#26a69a"), (board, "#66bb6a"), (holder, "#f2c14e")])),
             ("Lid on the box", render([(base, "#26a69a"), (lid, "#ff8a65")]))]
    fig, axes = plt.subplots(1, 2, figsize=(14, 5.8))
    for ax, (title, image) in zip(axes, views):
        ax.imshow(image)
        ax.set_title(title)
        ax.set_axis_off()
    fig.suptitle("ScopeCare rounded box: DRAFT, estimated sizes (88 x 100 x 29 mm)")
    fig.tight_layout()
    fig.savefig(path, dpi=100)


if __name__ == "__main__":
    assert len(base.decompose()) == 1 and len(lid.decompose()) == 1, "loose pieces"
    for name, a, b in [("board/base", board, base), ("holder/base", holder, base),
                       ("board/lid", board, lid), ("holder/lid", holder, lid),
                       ("lid/base", lid, base), ("board/holder", board, holder)]:
        overlap = (a ^ b).volume()
        print(f"{name}: overlap {overlap:.1f} mm3")
    size = np.ptp(triangles(base + lid).reshape(-1, 3), axis=0)
    print("outside size mm:", np.round(size, 1))
    save_stl(base, OUT / "scopecare_base.stl")
    save_stl(lid.translate((0, 0, -(RIM + LID_T))).rotate((180, 0, 0)), OUT / "scopecare_lid.stl")
    picture(OUT / "preview.png")
