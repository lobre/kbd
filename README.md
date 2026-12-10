# kbd

A simple layout, laptop first. It started on the laptop with
[keyd](https://github.com/rvaiya/keyd), to make a regular keyboard a bit
more ergonomic. I then ported the same shape to QMK for my Planck (rev5),
Preonic (Drop rev3) and Reviung41, so all my keyboards share one layout.

It adds small niceties, not a new idea of what a keyboard is. A traditional
keyboard stays familiar, and the price is that some things stay
unergonomic, like pinky stretches. I chose that tradeoff to stay close to
the common world.

I use it on a laptop. Either on the go with its own keyboard, or at my desk
with the laptop on a dock and an external keyboard. The laptop keyboard is
always within reach, so I need no layers for function or media keys: for
those rare keys, I reach for the laptop. New layers would be easy to add. I
don't own a desktop computer anymore.

It pairs well with software layouts that fit on the 30 central keys and put
programming symbols under <kbd>AltGr</kbd>, such as
[QWERTY-Lafayette](https://qwerty-lafayette.org) or
[Ergo-L](https://ergol.org).

It borrows two ideas from the
[shaka gesture](https://github.com/lobre/shaka34/blob/main/gesture/README.md)
of my previous layout, [shaka34](https://github.com/lobre/shaka34):

- the thumb + pinky position of the surfers' shaka sign, used for
  <kbd>Ctrl</kbd>+<kbd>Space</kbd>;
- switching to another variation of a layer while still holding its key,
  used for the upper layer.

Both are detailed below.

## Layout

![Layout](docs/layout.png)

The 30 central keys hold the letters. Each side gets one extra column, and
the thumbs get <kbd>Space</kbd> with <kbd>Meta</kbd>, <kbd>Alt</kbd> and
<kbd>AltGr</kbd> around it, as on a common keyboard.

<kbd>Shift</kbd>, <kbd>Alt</kbd>, <kbd>AltGr</kbd> and <kbd>Meta</kbd> are
one-shot: tap one and it applies to the next key. They chain, so tap
<kbd>Shift</kbd> then <kbd>Alt</kbd> and the next key gets both. Hold them
and they work as usual.

<kbd>Ctrl</kbd> is sadly not one-shot. Its spot at the end of the home row
is gold, so it also holds <kbd>Esc</kbd> and <kbd>Enter</kbd>: tap for them,
hold for <kbd>Ctrl</kbd>. Two things on one key means no one-shot, a price
worth paying.

Press both <kbd>Shift</kbd> to toggle <kbd>Caps Lock</kbd>.
<kbd>Shift</kbd>+<kbd>Backspace</kbd> sends <kbd>Delete</kbd>, and holding
<kbd>Backspace</kbd> deletes a word.

### Numpad

![Numpad](docs/numpad.png)

Hold <kbd>Tab</kbd> for the numpad. I went back and forth between a number
row and a numpad, and kept the numpad: it sits under the right hand,
opposite the <kbd>Tab</kbd> that triggers it. Keyboards with a number row on
top, like the Preonic, get both.

### Upper

![Hold Space](docs/space.png)

Holding <kbd>Space</kbd> raises the upper layer. It only has two clusters on
the home row, and nothing else, to keep it simple:

- <kbd>D</kbd> <kbd>F</kbd>, the tab cluster:
  <kbd>Shift</kbd>+<kbd>Tab</kbd> / <kbd>Tab</kbd>, to move back and forth
  between fields, links, buttons or completion items in editors. It comes
  from the VimNav layer of [Arsenik](https://github.com/OneDeadKey/arsenik)
  and its [Selenium](https://onedeadkey.github.io/selenium/) variant. These
  keys are very comfortable to hit.
- <kbd>H</kbd> <kbd>J</kbd> <kbd>K</kbd> <kbd>L</kbd>, the arrow cluster:
  vim-like arrows.

Similar to the shaka gesture effect, the first cluster you touch swaps the
held layer for a variation, until you release <kbd>Space</kbd>. But no
single key does it: any key of a cluster does, and each cluster leads to its
own variation.

Start with <kbd>H</kbd> <kbd>J</kbd> <kbd>K</kbd> <kbd>L</kbd> and you switch
to the arrow layer, made for moving and scrolling: <kbd>D</kbd> <kbd>F</kbd>
become <kbd>Page Up</kbd> / <kbd>Page Down</kbd>, or <kbd>Home</kbd> /
<kbd>End</kbd> when held. Handy to read a web page.

Start with <kbd>D</kbd> <kbd>F</kbd> and <kbd>H</kbd> <kbd>J</kbd>
<kbd>K</kbd> <kbd>L</kbd> stay plain arrows, so you can mix <kbd>Tab</kbd>
and arrows, like when filling a web form.

### Ctrl + Space

![Ctrl + hold Space](docs/ctrl-space.png)

Hold <kbd>Ctrl</kbd> with the pinky and <kbd>Space</kbd> with the thumb: the
shaka position. <kbd>D</kbd> <kbd>F</kbd> then send
<kbd>Ctrl</kbd>+<kbd>Shift</kbd>+<kbd>Tab</kbd> /
<kbd>Ctrl</kbd>+<kbd>Tab</kbd> to switch browser tabs, the main use of this
layer.

<kbd>H</kbd> / <kbd>L</kbd> also jump by word, as <kbd>Ctrl</kbd> on arrows
usually does. Hold them to go to the start or end of the line
(<kbd>Home</kbd> / <kbd>End</kbd>).

## Reviung41

![Reviung41](docs/reviung.jpg)

The board I use the most at my desk. Unlike the Planck and Preonic grids, it
has column stagger and splits the halves at an angle, which makes it the
most ergonomic of the three. It is also the only low profile one.

| Where             | Keys | Switch             | Force | Type    |
| ----------------- | ---- | ------------------ | ----- | ------- |
| Space (1.5u)      | 1    | Pink               | 20 g  | Linear  |
| Other thumb keys  | 4    | Pro Red            | 35 g  | Linear  |
| Rest of the board | 36   | Sunset (holykeebs) | 40 g  | Tactile |

The stock 2u space has no stabilizer, so pressing it on the sides did not
always register. I swapped it for a 1.5u cap on the very light Pink switch.

The pinky columns stay tactile: Tab, Esc, Enter and Backspace need some
commitment, so a bit of resistance helps.

## keyd

On the laptop, keyd also applies the
[angle mod](https://colemakmods.github.io/ergonomic-mods/angle.html): the
bottom left row shifts one key to the left, starting on the ISO key next to
<kbd>Shift</kbd>, so the left wrist stays straight. On a staggered laptop
keyboard, it is the only way to fix the ergonomics.

By convention this repo lives in `~/src/github.com/lobre/kbd`.

```sh
sudo ln -sf ~/src/github.com/lobre/kbd/keyd.conf /etc/keyd/default.conf
sudo keyd reload
```

## QMK setup (once)

```sh
sudo apt install gcc-arm-none-eabi binutils-arm-none-eabi libnewlib-arm-none-eabi \
    gcc-avr binutils-avr avr-libc avrdude dfu-programmer dfu-util
pipx install qmk
qmk config user.qmk_home="$HOME/src/github.com/qmk/qmk_firmware"
cd ~/src/github.com/qmk/qmk_firmware && make git-submodule && util/install_udev.sh
cd ~/src/github.com/lobre/kbd && make setup
```

## Build and flash

```sh
make                # build all boards
make flash-planck   # or flash-preonic, flash-reviung
```

`make flash-*` waits for the board in boot mode: hold Tab while plugging it
in. The reset button also works (under the case on the Planck and Preonic,
double tap on the Reviung41's Sea-Picro).

The Reviung41 shows up as a USB drive `RPI-RP2` in boot mode; if the desktop
does not mount it, `udisksctl mount -b /dev/sdX1`.
