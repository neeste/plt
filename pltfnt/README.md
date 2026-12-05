# PLT Fonts (`pltfnt`)

Stroke-font definitions (`.txt`), compiled binary fonts (`.pft`), and TrueType font collections (`ttc/*.ttc`) for PLT.

## TrueType Font Collections

The eight original 64-unit hand-made PLT text fonts are converted to TrueType Collections (`.ttc`), each containing four style-linked faces (**Regular**, **Italic**, **Bold**, **Bold Italic**):

| Source | Collection | Family Name |
| --- | --- | --- |
| `stdfnt.txt` | `ttc/stdfnt.ttc` | PLT Standard |
| `stdfntii.txt` | `ttc/stdfntii.ttc` | PLT Standard II |
| `stdbis.txt` | `ttc/stdbis.ttc` | PLT Standard Bis |
| `altfnt.txt` | `ttc/altfnt.ttc` | PLT Alternate |
| `altbis.txt` | `ttc/altbis.ttc` | PLT Alternate Bis |
| `oldstd.txt` | `ttc/oldstd.ttc` | PLT Old Standard |
| `oldalt.txt` | `ttc/oldalt.ttc` | PLT Old Alternate |
| `ipa.txt` | `ttc/ipa.ttc` | PLT IPA |

The Hershey-derived 21-unit fonts (`cmp*`, `smp*`, `tr*`, `duprom*`, `gth*`) and symbol fonts (`ftyp 2`: `symfnt`, `audsym`, `oldsym`) are not part of the default build. `pltfnt2ttf.py` can convert a Hershey text font on demand (note that blackletter clogs above ~2.4/21 and script above ~2.2/21); symbol fonts are unsupported because their `lft`/`adv` fields carry `styp`/`sfac` metadata instead.

### Regenerating

Requires Python 3 with `fonttools` and `shapely` (`pip install fonttools shapely`):

```sh
make -f makefile.mac ttc
```

This runs `makettc.py` to rebuild `ttc/*.ttc` and mirrors them to `../web/fonts/plt_*.ttc` when that directory is present. To convert a single font or emit standalone `.ttf` files:

```sh
python3 pltfnt2ttf.py stdfnt.txt -o ttc/stdfnt.ttc --name "PLT Standard"
python3 pltfnt2ttf.py stdfnt.txt --ttf --name "PLT Standard"
```

### Design & Metrics

- **Stroke weights**: Regular pen width = `fchh * 4.5 / 64`, Bold = `fchh * 9 / 64` (2x), expanded with round caps and joins.
- **Italic**: Synthetic oblique with a 10° shear about the baseline applied to the pen path *before* stroke expansion, preserving a round nib and matching legacy PLT text slanting. Advance widths are identical across all four faces.
- **Metrics**: UPM 1000; `fchh` (64) maps to 640 units. Cap height comes from `H`, x-height from `x`, space advance from `fchw` (55 -> 550).
- **Metadata**: `fsType = 0` (unrestricted embedding), `gasp` configured for antialiasing at all sizes (unhinted outlines), underline position `-120` with thickness matching the pen width (45 Regular, 90 Bold), copyright `© 1988-2026 Stephen Neely`, and full name IDs 0–6 for clean Font Book validation.

### `.txt` Format Notes

See `pltfnt.c`, `../out/getarc.c`, and `../out/dranodes.c` for the authoritative C implementation:

- `{ code lft adv` ... `}` defines a glyph at ASCII `code` with draw origin offset `lft`, advance width `adv`, and baseline `y = 0`.
- Commands: `m x y` (move), `d x y` (draw line), `a x y deg` (arc to `(x, y)` sweeping `deg` degrees; positive = CCW), `c x y` (full circle with current point and `(x, y)` diametrically opposite).
- After a `c` circle, the pen returns to its pre-circle position (`getarc` draws two 180° arcs out and back), which is required for stacked-circle glyphs such as `8`.
