# Elora keymap

Gallium with home row mods, for a Swedish keyboard setting on the computer. The Kyria uses the same layout in its own ZMK repository, so change both when a key moves.

The drawings above each layer in `keymap.c` show every key.

## Layers

| Layer | How to reach it |
| :--- | :--- |
| Gallium | The normal layer |
| Plain | Gallium without home row mods. Adjust + right Space switches it on or off |
| Gaming | Adjust + M. Adjust + T goes back to Gallium |
| Gaming Extra | Hold the innermost left thumb key while gaming |
| Symbols | Hold Enter or P |
| Numbers | Hold S |
| Mouse | Hold right Space or `.`, or move the Ploopy trackball |
| Navigation | Hold Tab or F |
| Adjust | Hold the outermost left thumb key |

On Symbols, Numbers, Mouse and Navigation, tapping an outer bottom key locks the layer, and holding it is Shift.

## Home row mods

From the pinky inward: Cmd, Alt, Shift, Ctrl, on both hands. The left hand has left Shift and the right hand has right Shift. They are always on after a restart. While Adjust is held, right Space is green when they are on and red when they are off.

## Other features

- **Arcane keys** (innermost thumb keys): type the letter that would be awkward after the last one, or repeat it. The rules are in `arcane.c`.
- **Leader** (right hand, between Shift and `:`): short sequences for text and for snake, kebab, camel, path and dot case. They are listed in `leader_config.c`.
- **Å, Ä, Ö**: press A+O, E+U or A+`.` together.
- **Alt+Backspace**: hold E, then press Backspace. Only with home row mods on.
- **App switcher**: turn the encoder. H selects, A quits the app, E stops the timeout.

## Files

| File | Contents |
| :--- | :--- |
| `keymap.c` | Layers, combos and what the custom keys do |
| `gallium_defs.h` | Layer list and key names |
| `config.h` | Times and feature settings |
| `tap_hold.c` | When a key counts as tapped or held |
| `swedish_typing.c` | Swedish letters for Sentence Case and Caps Word |
| `arcane.c`, `leader_config.c`, `app_switcher.c`, `ploopy.c` | One feature each |
| `rgb_config.c`, `rgb_config.h` | Lighting, and the name of each LED |
| `split_sync.c` | What the half with the cable sends to the other half |

## Building

From the root of the repository:

```sh
make clean && make elora
```

Flash `elora_left.uf2` and `elora_right.uf2` together, since both halves must agree on what they send each other.
