# Lilac Ripple for the Keychron Q1 Ultra 8K

Custom firmware for the **Keychron Q1 Ultra 8K (ANSI)** that adds two reactive RGB effects, eight scene effects and a party effect to
Keychron's own firmware. Everything else is Keychron's stock 1.0.2 firmware, built from their
public ZMK source.

The effects port the reactive backlight of the 3D room on [noahbrauner.com](https://noahbrauner.com),
where the keyboard on the desk lights up as you type. This firmware puts the same light on the real
board.

> [!WARNING]
> Flashing custom firmware can leave your keyboard unusable. This build has been tested on one
> board only, and Keychron has published no recovery package for firmware 1.0.2. Read
> [Risks](#risks) before you flash anything.

## The effects

| Id | Name | What it does |
| --- | --- | --- |
| 25 | **Lilac Ripple** | Every key holds a steady base color, set by the keyboard's hue and saturation. A pressed key flashes light lavender, and rings of light travel out from it key to key, shifting from lavender to pink to cyan as they fade. Rings from fast typing stack (the last eight presses), and the board settles back to the base color within about 2 seconds. |
| 26 | **Lilac Rings** | The same flash and rings over a dark board, with no base fill. |
| 27 | **Lilac Glow** | A steady color (the keyboard's hue and saturation) that only moves when you type: the pressed key brightens toward a lighter tint and its neighbors glow softly. |
| 28 | **Lilac Drift** | Deep purple and rose flowing slowly across the board in a diagonal wave. |
| 29 | **Lilac Candle** | Warm amber, redder low and golden high, breathing slowly with a soft flicker. |
| 30 | **Lilac Ember** | Dark coals: every key glows deep red to orange and back on its own slow time. |
| 31 | **Lilac Sunrise** | Light rises from the bottom row to the top over about 40 seconds, deep red through orange and gold to a pale warm top, then holds with a gentle shimmer. |
| 32 | **Lilac Sunset** | A horizon: magenta and pink at the top, coral and orange at the bottom, swaying slowly. |
| 33 | **Lilac Rain** | Blue drops falling down a dark navy board. |
| 34 | **Lilac Aurora** | Green, teal and purple curtains, bright at the top, waving slowly. |
| 35 | **Lilac Burst** | A party: fireworks go off on random keys twice a beat (125 bpm) and race out across the board in rings of cyan, magenta, hot orange, hot pink, electric blue and violet, white sparks twinkle, and the whole board flashes on every beat, over a dim electric blue. It opens on a flash the moment it is set, so a few seconds of it make a burst. |

Effects 28 to 35 use their own colors, so hue and saturation don't change them.

The scene effects (27 to 34) and Lilac Burst (35) are in this source and build; release 1.0 has only 25 and 26.

In Lilac Ripple and Lilac Rings, typing **n, o, a, h** in a row plays a spectrum wave across the whole board for about
4.5 seconds.

The usual controls still work: brightness scales everything, and speed runs the effect from half
to one and a half times its normal pace. The LED under the knob stays dark, as on the website.
After a factory reset the backlight starts on Lilac Ripple over purple (#5a1fd6, hue 183,
saturation 218).

The firmware reports its version as `v1.0.2-ZK-lilac3` (`-lilac` before the scene effects, `-lilac2` with them but before Lilac Burst), so the Launcher and other tools can tell
it from Keychron's.

### What it looks like on the website

These are renders of the effect on the website's 3D keyboard, not photos of the real board. The
real LEDs show the same colors and timing but look different under keycaps.

<p>
  <img src="docs/website-ripple.png" width="32%" alt="The website's 3D keyboard with one key flashing lavender and a ring spreading from it">
  <img src="docs/website-stacking.png" width="32%" alt="The website's 3D keyboard with several rings overlapping">
  <img src="docs/website-noah-wave.png" width="32%" alt="The website's 3D keyboard lit in a spectrum across the board">
</p>

From left: a key press and its ripple, fast typing with ripples stacking, and typing "noah" for the
spectrum wave (all on the website).

## Supported hardware

- **Only** the Keychron Q1 Ultra 8K, **ANSI** layout (USB id `3434:1210`).
- Built on Keychron's firmware **1.0.2**. Check the Launcher's Firmware Update page: if your board
  reports a different version, do not flash this.

ISO and JIS boards, the plain Q1, Q1 Pro, Q1 Max and every other Keychron model are **not**
supported. Their layouts and LED maps differ, and this image will not work on them.

## Risks

Use this firmware at your own risk. Before you flash it, know that:

- **It has been tested on one board.** It was built for and flashed to a single Q1 Ultra 8K ANSI,
  where it runs and both effects work. That is the whole test record.
- **The board has a single firmware slot.** There is no backup image on the keyboard to fall back
  to. If a flash goes wrong, the board may not boot.
- **Keychron has published no recovery package for 1.0.2.** If the board will not boot, there is
  no official tool to bring it back. You would have to contact Keychron support.
- **2.4 GHz may behave slightly differently.** Keychron's public source builds against the public
  Realtek radio library, which may not match the one in Keychron's official images. If you rely on
  the 2.4 GHz dongle, test it after flashing.
- **Nothing here is endorsed or supported by Keychron.** Flashing custom firmware may affect your
  warranty.

## Flash it

You need Chrome (or another browser with WebHID) on a computer, the USB cable, and
`q1-ultra-8k-ansi-lilac.bin` from the
[latest release](https://github.com/SwiftlyNoah/q1-ultra-lilac/releases/latest). Check its
SHA-256 against the one in the release notes first:

```sh
shasum -a 256 q1-ultra-8k-ansi-lilac.bin
```

Keychron Launcher used to have a hidden file picker for local firmware (clicking the version
number six times). Launcher V1.5.6 no longer exposes it: the code is still there, but nothing calls
it. What works is letting the Launcher run its normal update while the page serves your file in
place of the official download. These are the steps that flashed the tested board:

1. Set the keyboard's mode switch to **Cable** and connect it over USB. Keep the cable in until the
   flash has finished and the board has restarted.
2. Open [launcher.keychron.com](https://launcher.keychron.com) in Chrome, connect the keyboard,
   and open **Firmware Update**.
3. Open DevTools (View > Developer > JavaScript Console, or Cmd+Option+J on a Mac,
   Ctrl+Shift+J elsewhere). Chrome may ask you to type `allow pasting` before it accepts a paste.
   Paste this and press Enter:

   ```js
   (() => {
     const input = Object.assign(document.createElement("input"), {
       type: "file",
       id: "q1fw",
       accept: ".bin",
     });
     input.style.cssText = "position:fixed;top:12px;left:12px;z-index:2147483647";
     document.body.append(input);

     input.addEventListener("change", () => {
       const file = input.files[0];
       if (!file) return;
       const url = URL.createObjectURL(file);
       const isFirmware = (target) => /\.bin(\?|$)/i.test(String(target));

       const open = XMLHttpRequest.prototype.open;
       XMLHttpRequest.prototype.open = function (method, target, ...rest) {
         return open.call(this, method, isFirmware(target) ? url : target, ...rest);
       };

       const fetch = window.fetch;
       window.fetch = (target, init) => {
         const href = target instanceof Request ? target.url : target;
         return fetch(isFirmware(href) ? url : target, init);
       };

       console.log(`Firmware downloads now return ${file.name} (${file.size} bytes).`);
     });
   })();
   ```

4. A file picker appears at the top left of the page. Choose `q1-ultra-8k-ansi-lilac.bin`.
5. Check that the Launcher shows **Firmware size: 297.07 KB** (304,196 bytes). If it shows any
   other size, stop: reload the page, which undoes the snippet, and start again from step 2.
6. Click **Start Upgrading**, then **Flash Firmware**, and wait for it to finish. Do not unplug the
   cable, close the tab or let the computer sleep while it runs.

The snippet only changes the page you ran it in. Reloading the tab removes it.

## Use the effects

Keychron Launcher's Backlight page builds its effect list from its own copy of the keyboard's
definition, so it may not list effects 25 to 35. Either:

- **Load the included definition.** In the Launcher's **Design** tab, load
  [`launcher/q1ultra_via_lilac.json`](launcher/q1ultra_via_lilac.json). The effect menu then
  lists the Lilac effects after Keychron's own.
- **Set the effect by command.** The firmware speaks the VIA custom value protocol: the RGB matrix
  is channel `3`, the effect is value id `2`. Set effect 25 (Lilac Ripple), 26 (Lilac Rings), a scene effect (27 to 34) or Lilac Burst (35),
  then save, with these raw HID reports:

  | Report | Meaning |
  | --- | --- |
  | `07 03 02 19` | set value, channel 3, effect, 25 (Lilac Ripple) |
  | `07 03 02 1A` | set value, channel 3, effect, 26 (Lilac Rings) |
  | `09 03` | save channel 3 |

Once an effect is on, the Launcher's color, brightness and speed controls work as usual.

## Back to stock

Reload launcher.keychron.com so no snippet is running, connect over USB in Cable mode, open
**Firmware Update** and run a normal update. The Launcher downloads Keychron's official 1.0.2 image
and flashes it over this one.

## Build it yourself

The release image is built from this repository with `build.sh`. You need:

- An Apple Silicon Mac or an x86_64 Linux machine (Keychron's image header tool ships for those,
  and their build refuses Intel Macs and ARM Linux).
- [uv](https://docs.astral.sh/uv/), git and curl.
- About 2.5 GB of disk.

```sh
./build.sh setup   # once: Python tools, the Zephyr SDK and the sources, with the patch applied
./build.sh         # builds out/q1-ultra-8k-ansi-lilac.bin and a stock image to compare
test/run.sh        # runs the effects on the host against a stub of the RGB matrix
```

Everything stays inside the repository folder (`.venv`, `.sdk`, `ws`, `build`, `out`), all of it
ignored by git.

`setup` clones [Keychron/zmk](https://github.com/Keychron/zmk) at commit `7f8d167` (branch
`rtl8762g`), applies [`patches/lilac-ripple.patch`](patches/lilac-ripple.patch), and pins Keychron's
Zephyr fork and Realtek HAL to the commits the release was built from. The effects live in
`app/src/rgb/lilac_ripple.c`, `app/src/rgb/lilac_scenes.c` and `app/src/rgb/lilac_burst.c` in the patch, behind `CONFIG_ZMK_RGB_EFFECT_LILAC_RIPPLE`
([`lilac.conf`](lilac.conf)); without it the same tree builds Keychron's stock firmware. The patch
also fixes Keychron's build so their header tool is picked by the build machine rather than the
target, which lets it build on a Mac at all.

A fresh build matches the release image byte for byte except for the build time stamp the
firmware reports and the image header's SHA-256, which covers it.

## License

The patch, scripts, tests and launcher definition in this repository are MIT licensed
([LICENSE](LICENSE)). The built firmware also contains ZMK (MIT), Keychron's code (MIT, with some
QMK-derived files under GPL 2.0 or later), Zephyr and the Realtek HAL (Apache 2.0), each under its
own license; see [NOTICE](NOTICE). Each release attaches the patched ZMK source next to the image.
