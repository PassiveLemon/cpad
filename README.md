# cpad
A C based client for a DIY macropad.

Cpad listens to an Arduino macropad and runs commands or shell scripts based on key.

# Dependencies
- Linux, other platforms are not supported.
- A user in the "uinput" and "dialout" group. You can use sudo privileges but if you want to use this as a daemon to run shell commands, sudo is not recommended.
- `libevdev` and `cJSON`

## 3D Model
https://www.printables.com/model/1400774-macropad

# Usage
### Nix:
- You can get the package in my [flake repository](https://github.com/PassiveLemon/lemonake).
### Source:
- Clone the repo, cd to src
- Build with `make install`
- Edit the generated config file in your `~/.config/cpad/config.json`.
- You can also supply a config file with `-f="<path to config.json>"`, and a serial port with `-p="<port>"`

> [!IMPORTANT]
> If your pad ever disconnects, the device name may change. To prevent errors that happen with this, run with the port option set to your device in `/dev/serial/by-id/`

# Configuration (config.json)
The currently intended way to configure Cpad is by the config.json.
By default, it will create the config file like so:
```json
{
  "0": {
    "keyType": 0,
    "keyAction": "114",
    "keyRepeat": true
  }
  "1": {
    "keyType": 0,
    "keyAction": "115",
    "keyRepeat": true
  }
}
```

Each key is indexed at the keys pad index. The `keyType` attribute sets how Cpad reads the `keyAction` attribute, which is what the key actually does. `keyRepeat` just toggles repeat on hold.

`"keyType": 0` is used to simulate a key input. Its action is a key code to emulate (Must be a string). Find the key code to use from [libevdev](https://github.com/PassiveLemon/libevdev-nim/blob/4d9b3581df1b95ffc400ae965958039e0687f1d0/libevdev/linux/input.nim#L158).
```
"0": {
  "keyType": 0,
  "keyAction": "164",
  "keyRepeat": false,
},
```

`"keyType": 1` is used to run a shell command. This is mostly for complex scripts or any action that isn't supported as a key type in libevdev. As always, audit your commands before they run. Ex:
```
"0": {
  "keyType": 1,
  "keyAction": "playerctl play-pause",
  "keyRepeat": false,
},
```

`"keyType": 2` is used to run a sequence of keys. Its action should be a string with space separated key codes. Ex:
```
"0": {
  "keyType": 2,
  "keyAction": "50 30 46 19 24",
  "keyRepeat": false,
},
```

# Custom pads
If you are creating your own pad, there are a few requirements for it to work:
- It must communicate over serial
- It must communicate in 2 character chunks (Ex: "71, 70") with the first char being an integer 0-9 and the second the press state (int 0/1).

You also will likely need to modify the Arduino sketch for your board, pins, and keymap.

