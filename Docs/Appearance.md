# Appearance

The colors and the outlines of the avatar: what was decided, why, and what differs from PANTHEON's notation. The exact values are in the code.

## Colors

Decisions, unless marked:
- The skin, the eyes and the hair have two values each, as in the notation: `Melanin`, from the lightest color (-1) to the darkest (1), and `Hue`, from yellowish (-1) to reddish (1).
- Each one has a table of colors in its own class, and the values in between are interpolated (fact).
- The meaning of the values is that of the notation. The colors may be different, because here the drawing is flat, with no light and with black outlines.
- The files of version 0.1 keep the quantities of the old palette. When one of them is opened, the program calculates the color and uses the closest values in the new table, so the color may change a little (fact).
- The palette gave way to sliders because one click on it changed four quantities at once, and a command carries only one value.

### What differs from the notation

| | Here | Why |
|---|---|---|
| Skin | Lighter at -1, and more olive on the yellowish side | In a drawing with no light, the colors of the notation looked dark and reddish |
| Eyes | The reddish brown is `#74412A`, and not `#7A3A22` | It looked like a red eye |
| Hair | More vivid blonds and reds, lighter browns, one more row at -0.4, and black as `#1C1818` | The colors of the notation looked dull, and the blond looked greenish. Pure black hid the locks |

The colors of the hair were adjusted from 11 open sets of emojis and avatars, where blond is a vivid yellow: OpenMoji, Twemoji, Noto, Fluent, EmojiOne, Big Heads and five from DiceBear (fact).

## Outlines

Decisions, unless marked:
- Each polygon has the width and the color of its own outline. With 0, the outline is not drawn.
- The lines on the outside have 2 pixels. Those inside the face are thinner: 1.5 in the nose, the mouth and the eyelids, and 1 in the ears and the irises.
- The line of the iris is a dark tone of its own color. Without a line, light eyes mixed with the white. With a black one, the look got harder.
- With long hair, three lines run side by side at the ear. With 2 pixels each, there was no space left for the color, and the place looked like a black spot (fact).
- The ear is in front of the hair at the back. The opposite, which hid it, was rejected.
- The anti-aliasing softens the lines, and allows widths such as 1.5 (fact).
