# zmk-oled-boot-off

ZMK module that keeps the OLED panel off after boot. ZMK normally lights the display on any
keypress, so without this the screen turns on by itself. Here it stays off until the user
toggles it with `&ol_pwr` (a keymap binding of the `zmk-oled-brightness` module).

## Requirements

- ZMK with display support (`CONFIG_ZMK_DISPLAY=y`) and a `zephyr,display` chosen node.
- `zmk-oled-brightness` (https://github.com/mctechnology17/zmk-oled-brightness), which provides
  `&ol_pwr` and `zmk_oled_power_set()`.

## Usage

Add both modules to `config/west.yml`:

```yaml
manifest:
  remotes:
    - name: ironwolf
      url-base: https://github.com/IronWolf65
    - name: mctechnology17
      url-base: https://github.com/mctechnology17
  projects:
    - name: zmk-oled-boot-off
      remote: ironwolf
      revision: main
    - name: zmk-oled-brightness
      remote: mctechnology17
      revision: main
```

Enable in the keyboard's `.conf`:

```
CONFIG_ZMK_OLED_BRIGHTNESS=y
CONFIG_ZMK_DISPLAY_BLANK_ON_IDLE=n
```

`CONFIG_ZMK_DISPLAY_BLANK_ON_IDLE=n` is required: otherwise ZMK wakes the display on the first
keypress and the module's boot-off state is lost. Toggle the panel with a keymap binding, e.g.

```
&ol_pwr ZMK_OLED_POWER_TOGGLE
```

## How it works

A delayed work item waits (up to a few seconds) for `zmk_display_is_initialized()`, then calls
`zmk_oled_power_set(ZMK_OLED_POWER_OFF)` via a `SYS_INIT` at `CONFIG_APPLICATION_INIT_PRIORITY`.
The module is a no-op unless the chosen display and `CONFIG_ZMK_OLED_BRIGHTNESS` are present.

## License

MIT
