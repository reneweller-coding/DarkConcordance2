"""Sund's surfaces (a station grown out of hulls, frames and containers): enamelled plate for the house fronts, ribbed and
studded deck plates with a brass inlay for the square, ribbed plates for the alleys, polymer panels for shops and
offices, dark polished composite for the Hansetag, padded bulkheads for the bars, a moss-grown mesh for the park.
Drawn from heights and noise, no model: the same seed, the same pictures; three variants each (_v1, _v2 wear
differently, the seams stay).

    py -3 tools/make_sund.py
    py -3 tools/make_dds.py --only sundplate sundplate_v1 ... (every name it prints)

Writes assets/textures/<name>_{albedo,normal,orm}.png.
"""
import os

import numpy as np
from PIL import Image

from make_grime import TEX, fbm, smooth, tnoise

S = 1024
yy, xx = np.mgrid[0:S, 0:S].astype(np.float32)


def wrap(d):
    """A distance on the torus."""
    d = np.abs(d) % S
    return np.minimum(d, S - d)


def rect(x0, y0, w, h):
    """Signed distance inwards from the edge of a rectangle on the torus (negative outside)."""
    dx = w * 0.5 - wrap(xx - (x0 + w * 0.5))
    dy = h * 0.5 - wrap(yy - (y0 + h * 0.5))
    return np.minimum(dx, dy)


def stamp(into, cx, cy, r, shape):
    """A round mark of radius r at (cx, cy) on the torus, laid into `into` (only its own window is computed)."""
    reach = int(r) + 2
    ys = np.arange(int(cy) - reach, int(cy) + reach + 1)
    xs = np.arange(int(cx) - reach, int(cx) + reach + 1)
    d = np.hypot(xs[None, :] - cx, ys[:, None] - cy)
    win = np.ix_(ys % S, xs % S)
    into[win] = np.maximum(into[win], shape(d, r))


def disc(into, cx, cy, r):
    stamp(into, cx, cy, r, lambda d, rr: np.clip(rr - d + 0.5, 0.0, 1.0))


def dome(into, cx, cy, r):
    stamp(into, cx, cy, r, lambda d, rr: np.sqrt(np.clip(1.0 - (d / rr) ** 2, 0.0, 1.0)))


def normals(h, strength):
    """A tangent-space normal map (OpenGL: green up) from a height in pixels."""
    gx = (np.roll(h, -1, 1) - np.roll(h, 1, 1)) * 0.5 * strength
    gy = (np.roll(h, -1, 0) - np.roll(h, 1, 0)) * 0.5 * strength
    n = np.stack([-gx, gy, np.ones_like(h)], axis=2)
    n /= np.linalg.norm(n, axis=2, keepdims=True)
    return n * 0.5 + 0.5


def write(name, albedo, height, rough, metal, ao=None):
    if ao is None:
        ao = np.ones((S, S), np.float32)
    for kind, data in (("albedo", albedo), ("normal", normals(height, 1.0)),
                       ("orm", np.stack([ao, rough, metal], axis=2))):
        Image.fromarray((np.clip(data, 0.0, 1.0) * 255.0 + 0.5).astype(np.uint8)).save(
            os.path.join(TEX, "%s_%s.png" % (name, kind)))
    print(name, "mean", np.round(albedo.reshape(-1, 3).mean(0) * 255))


def rgb(r, g, b):
    return np.array([r, g, b], np.float32) / 255.0


def paint(col, mask, colour):
    return col * (1.0 - mask[..., None]) + mask[..., None] * colour


def wear(rng, near, amount):
    """Chips in the paint: ragged spots, mostly near the edges (`near`, 0..1)."""
    big = fbm(S, rng, (16, 32, 64, 128))
    patch = smooth(0.45, 0.75, fbm(S, rng, (4, 8)))
    return smooth(0.66, 0.70, big + 0.16 * near * patch + amount - 0.06) * np.clip(near + 0.25 * patch, 0.0, 1.0)


def plates(name, v):
    """Enamelled ship's plate: three strakes a tile, butt joints staggered, weld beads, rivet rows, chips, runs."""
    rng = np.random.default_rng(400 + v)
    grain = fbm(S, rng, (64, 128, 256))
    dirt = fbm(S, rng)
    h = np.zeros((S, S), np.float32)
    seam = np.zeros((S, S), np.float32)
    near = np.zeros((S, S), np.float32)
    col = np.ones((S, S, 3), np.float32) * rgb(196, 192, 184)
    rivets = np.zeros((S, S), np.float32)
    course = S / 3.0
    for k in range(3):
        y0 = k * course
        for i, (x0, w) in enumerate((((k * 190) % S, 620), ((k * 190 + 620) % S, S - 620))):
            d = rect(x0, y0, w, course)
            inside = np.clip(d, 0.0, 1.0)
            col *= (1.0 + inside * 0.05 * (((k + i) % 3) - 1))[..., None]
            h += np.clip(d / 14.0, 0.0, 1.0) * 2.0 * inside   # (each plate a little proud, its edges rounded)
        yd = wrap(yy - y0)
        seam = np.maximum(seam, smooth(7.0, 3.0, yd))
        near = np.maximum(near, smooth(70.0, 8.0, yd))
        for x0 in ((k * 190) % S, (k * 190 + 620) % S):
            xd = wrap(xx - x0)
            inrow = (((yy - y0) % S) < course).astype(np.float32)
            seam = np.maximum(seam, smooth(6.0, 3.0, xd) * inrow)
            near = np.maximum(near, smooth(50.0, 6.0, xd) * inrow)
            for y in np.arange(y0 + 34, y0 + course - 20, 46):
                for off in (-22, 22):
                    dome(rivets, x0 + off, y, 8.0)
        for x in np.arange(24, S, 51.2):
            for off in (-22, 22):
                dome(rivets, x, y0 + off, 8.0)
    bead = seam * (3.0 + 2.0 * tnoise(S, 128, rng))
    h += bead + rivets * 5.0 + grain * 0.5
    col *= (0.9 + 0.2 * grain)[..., None]
    col *= (0.84 + 0.2 * smooth(0.2, 0.75, dirt))[..., None]
    # Runs of grime down from the seams and rivets.
    streak = np.tile(tnoise(S, 64, rng)[:1, :], (S, 1))
    runs = smooth(0.6, 0.85, streak) * smooth(120.0, 0.0, (yy % course))
    col *= (1.0 - 0.22 * runs)[..., None]
    col *= (1.0 - 0.18 * smooth(0.0, 1.0, seam))[..., None]
    col += (rivets * 0.07)[..., None]
    chip = wear(rng, np.maximum(near, rivets), 0.02 * v)
    rim = np.clip(np.maximum(np.roll(chip, 3, 0), np.roll(chip, 3, 1)) - chip, 0.0, 1.0)
    col = paint(col, chip, rgb(104, 96, 90))
    col = paint(col, chip * smooth(0.55, 0.75, fbm(S, rng, (64, 128))), rgb(150, 150, 148))
    col = paint(col, rim * 0.6, rgb(228, 224, 214))
    h -= chip * 1.2
    rough = np.clip(0.42 + 0.25 * (1.0 - smooth(0.3, 0.7, dirt)) - 0.08 * chip, 0.2, 0.8)
    ao = 1.0 - 0.35 * np.clip(seam - 0.3, 0.0, 1.0)
    write(name, col, h, rough, 0.1 + 0.6 * chip, ao)


def deck(name, v, brass, layout, base, studs_in):
    """Deck plates in large fields: ribbed or studded, bolted at their edges, worn bright on top."""
    rng = np.random.default_rng(500 + v + (0 if brass else 50))
    grain = fbm(S, rng, (64, 128, 256))
    dirt = fbm(S, rng)
    lanes = smooth(0.45, 0.8, fbm(S, rng, (3, 6, 12)))
    h = np.zeros((S, S), np.float32)
    col = np.ones((S, S, 3), np.float32) * base
    top = np.zeros((S, S), np.float32)   # what boots wear
    gap = np.ones((S, S), np.float32)
    bolts = np.zeros((S, S), np.float32)
    for i, (x0, y0, w, hh) in enumerate(layout):
        d = rect(x0, y0, w, hh)
        inside = np.clip(d, 0.0, 1.0)
        gap *= 1.0 - np.clip(d - 3.0, 0.0, 1.0)
        col *= (1.0 + inside * 0.045 * ((i % 3) - 1))[..., None]
        h += np.clip((d - 3.0) / 8.0, 0.0, 1.0) * 4.0
        field = np.clip(d - 30.0, 0.0, 1.0)
        if i in studs_in:
            marks = np.zeros((S, S), np.float32)
            for row, y in enumerate(np.arange(y0 + 46, y0 + hh - 36, 40)):
                for x in np.arange(x0 + 46 + (row % 2) * 24, x0 + w - 36, 48):
                    dome(marks, x, y, 11.0)
            top = np.maximum(top, marks * field)
        else:
            rib = smooth(9.0, 5.0, np.abs(((yy - y0 - 40) % 36) - 18))
            ends = np.clip(d - 34.0, 0.0, 6.0) / 6.0
            top = np.maximum(top, rib * ends)
        for x in (x0 + 17, x0 + w * 0.5, x0 + w - 17):
            for y in (y0 + 17, y0 + hh - 17):
                disc(bolts, x, y, 7.0)
    h += top * 4.0 - bolts * 2.0 + grain * 0.7
    col *= (0.88 + 0.24 * grain)[..., None]
    col *= (0.8 + 0.28 * smooth(0.2, 0.8, dirt))[..., None]
    col *= (1.0 + 0.32 * top * (0.5 + lanes))[..., None]
    col *= (1.0 + 0.1 * lanes)[..., None]
    col = paint(col, bolts, rgb(62, 56, 50))
    col = paint(col, gap * 0.92, rgb(34, 30, 28))
    rough = np.clip(0.56 - 0.2 * top * lanes - 0.08 * lanes + 0.2 * (1.0 - dirt), 0.3, 0.85)
    metal = 0.18 + 0.3 * top * lanes
    ao = 1.0 - 0.3 * gap
    if brass:
        # The inlay: a band of brass along one seam, two thin lines beside it, rivets in it.
        band = smooth(13.0, 11.0, wrap(yy - 0.0))
        lines = smooth(4.0, 2.0, np.abs(wrap(yy - 0.0) - 22.0))
        screws = np.zeros((S, S), np.float32)
        for x in np.arange(32, S, 128):
            disc(screws, x, 0, 5.0)
        inlay = np.maximum(band, lines)
        col = paint(col, inlay, rgb(186, 146, 78) * (0.8 + 0.35 * grain)[..., None])
        col = paint(col, screws, rgb(110, 84, 46))
        h = h * (1.0 - inlay) + inlay * 4.0
        rough = rough * (1.0 - inlay) + inlay * 0.34
        metal = metal * (1.0 - inlay) + inlay * 0.75
    write(name, col, h, rough, metal, ao)


def panels(name, v, cells, base, roughness, line, brass):
    """Polymer or composite panels: large squares with rounded corners, a thin joint (of brass where asked)."""
    rng = np.random.default_rng(600 + v + cells)
    grain = fbm(S, rng, (128, 256))
    cloud = fbm(S, rng, (4, 8, 16, 32))
    scuff = smooth(0.62, 0.8, fbm(S, rng, (8, 16, 64)))
    step = S / cells
    r = 26.0
    qx = np.maximum(r - np.minimum(xx % step, step - xx % step), 0.0)
    qy = np.maximum(r - np.minimum(yy % step, step - yy % step), 0.0)
    edge = np.minimum(np.minimum(xx % step, step - xx % step), np.minimum(yy % step, step - yy % step))
    edge = np.where((qx > 0) & (qy > 0), r - np.hypot(qx, qy), edge)   # inwards from the panel's rounded edge
    joint = smooth(line + 1.0, line - 1.0, edge)
    h = np.clip((edge - line) / 9.0, 0.0, 1.0) * 3.0 + grain * 0.35
    col = np.ones((S, S, 3), np.float32) * base
    col *= (0.93 + 0.14 * grain)[..., None] * (0.9 + 0.2 * cloud)[..., None]
    col *= (1.0 + 0.12 * scuff)[..., None]
    rough = np.clip(roughness + 0.18 * scuff + 0.1 * (cloud - 0.5), 0.12, 0.85)
    metal = np.zeros((S, S), np.float32)
    if brass:
        col = paint(col, joint, rgb(190, 152, 84) * (0.85 + 0.3 * grain)[..., None])
        rough = rough * (1.0 - joint) + joint * 0.3
        metal = joint * 0.85
        h = h * (1.0 - joint) + joint * 3.0
    else:
        col = paint(col, joint, base * 0.4)
    write(name, col, h, rough, metal, 1.0 - 0.2 * joint * (0 if brass else 1))


def linoleum(name, v):
    """Cabin linoleum: broad sheets of a muted sea green, mottled and scuffed, a brass strip over each seam."""
    rng = np.random.default_rng(650 + v)
    grain = fbm(S, rng, (128, 256))
    fleck = smooth(0.6, 0.72, tnoise(S, 160, rng))
    cloud = fbm(S, rng, (4, 8, 16, 32))
    scuff = smooth(0.6, 0.82, fbm(S, rng, (8, 16, 64)))
    col = np.ones((S, S, 3), np.float32) * rgb(76, 78, 62)
    col *= (0.9 + 0.2 * grain)[..., None] * (0.84 + 0.32 * cloud)[..., None] * (1.0 + 0.18 * scuff)[..., None]
    col = paint(col, fleck * 0.6, rgb(132, 122, 96))
    strip = smooth(8.0, 6.0, wrap(xx))
    col = paint(col, strip, rgb(176, 140, 78) * (0.8 + 0.35 * grain)[..., None])
    h = strip * 3.0 + grain * 0.3
    rough = np.clip(0.48 + 0.2 * scuff - 0.18 * strip, 0.2, 0.8)
    write(name, col, h, rough, strip * 0.8)


def padded(name, v):
    """A padded bulkhead: quilted vinyl in upright channels, stitched, held by buttons to enamelled battens."""
    rng = np.random.default_rng(700 + v)
    grain = fbm(S, rng, (128, 256))
    cloud = fbm(S, rng, (4, 8, 16))
    chan, course = S / 6.0, S / 3.0
    u = (xx % chan) / chan
    w = (yy % course) / course
    puff = np.power(np.clip(np.sin(np.pi * u), 0.0, 1.0), 0.45) * np.power(np.clip(np.sin(np.pi * w), 0.0, 1.0), 0.25)
    h = puff * 22.0 + grain * 0.5
    col = np.ones((S, S, 3), np.float32) * rgb(196, 182, 150)
    col *= (0.93 + 0.14 * grain)[..., None] * (0.86 + 0.26 * cloud)[..., None] * (0.72 + 0.28 * puff)[..., None]
    batten = smooth(17.0, 15.0, np.minimum(yy % course, course - yy % course))
    col = paint(col, batten, rgb(58, 92, 80) * (0.9 + 0.2 * grain)[..., None])
    h = h * (1.0 - batten) + batten * 26.0
    buttons = np.zeros((S, S), np.float32)
    for k in range(3):
        for i in range(6):
            dome(buttons, (i + 0.5) * chan, k * course, 9.0)
    col = paint(col, buttons, rgb(186, 148, 84))
    h += buttons * 7.0
    rough = np.clip(0.55 + 0.2 * (cloud - 0.5) - 0.2 * batten - 0.2 * buttons, 0.2, 0.8)
    write(name, col, h, rough, buttons * 0.8, 0.65 + 0.35 * np.maximum(puff, batten))


def moss(name, v):
    """The park's ground: a steel mesh over the irrigation, moss grown over most of it."""
    rng = np.random.default_rng(800 + v)
    grain = fbm(S, rng, (128, 256))
    clumps = fbm(S, rng, (8, 16, 32, 64))
    cover = smooth(0.34, 0.54, clumps + 0.05 * v)
    pitch = S / 32.0
    bar = np.maximum(smooth(6.0, 4.0, np.abs((xx + yy) % pitch - pitch * 0.5)),
                     smooth(6.0, 4.0, np.abs((xx - yy) % pitch - pitch * 0.5)))
    col = np.ones((S, S, 3), np.float32) * rgb(34, 30, 28)
    col = paint(col, bar, rgb(92, 90, 84) * (0.8 + 0.35 * grain)[..., None])
    fine = fbm(S, rng, (96, 192))
    green = rgb(74, 100, 52) * (0.45 + 1.0 * fine)[..., None] * (0.8 + 0.4 * fbm(S, rng, (6, 12)))[..., None]
    col = paint(col, cover, green)
    h = bar * 4.0 + cover * (5.0 + 8.0 * fine)
    write(name, col, h, np.clip(0.55 + 0.35 * cover, 0.3, 0.95), 0.4 * bar * (1.0 - cover),
          0.7 + 0.3 * np.maximum(bar, cover))


def main():
    # (x, y, width, height) on the tile of 1024: the square's fields 1.5 to 2.5 m at 4 m a tile.
    square = ((0, 0, 640, 512), (640, 0, 384, 512), (384, 512, 640, 512), (0, 512, 384, 512))
    alley = ((0, 0, 512, 341), (512, 0, 512, 341), (256, 341, 512, 341), (768, 341, 512, 341),
             (0, 682, 512, 342), (512, 682, 512, 342))
    for v, tag in enumerate(("", "_v1", "_v2")):
        plates("sundplate" + tag, v)
        deck("sunddeck" + tag, v, True, square, rgb(146, 118, 94), (1, 3))
        deck("sundalley" + tag, v, False, alley, rgb(122, 106, 92), ())
        panels("sundpanel" + tag, v, 3, rgb(172, 150, 122), 0.5, 4.0, False)
        panels("sunddark" + tag, v, 2, rgb(76, 62, 70), 0.2, 4.5, True)
        linoleum("sundlino" + tag, v)
        padded("sundpad" + tag, v)
        moss("sundmoss" + tag, v)


if __name__ == "__main__":
    main()
