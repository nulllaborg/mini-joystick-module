"""Mini Joystick raw input monitor for Raspberry Pi OS."""
from time import monotonic, sleep
from smbus import SMBus

ADDRESS = 0x5A
BUTTONS = range(0x20, 0x25)


def monitor(bus):
    previous = {}
    next_axes = 0
    while True:
        try:
            x = bus.read_byte_data(ADDRESS, 0x10)
            y = bus.read_byte_data(ADDRESS, 0x11)
            buttons = {r: bus.read_byte_data(ADDRESS, r) for r in BUTTONS}
        except OSError as error:
            print(f"Read failed at 0x{ADDRESS:02X} — {error}")
            previous.clear()
            sleep(1)
            continue
        for reg, value in buttons.items():
            if previous.get(reg) != value:
                print(f"Button 0x{reg:02X} = {value}")
        previous = buttons
        if monotonic() >= next_axes:
            print(f"X={x} Y={y}")
            next_axes = monotonic() + 0.25
        sleep(0.01)


if __name__ == "__main__":
    try:
        device = SMBus(1)
        try:
            monitor(device)
        finally:
            device.close()
    except KeyboardInterrupt:
        pass
    except OSError as error:
        raise SystemExit(f"Cannot open /dev/i2c-1 — {error}")
