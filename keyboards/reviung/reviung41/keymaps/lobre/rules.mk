# holykeebs ships it with a Sea-Picro (RP2040) in place of the Pro Micro,
# and a Pimoroni trackball on its I2C pins. Pressing the ball is a left click.
CONVERT_TO = rp2040_ce
POINTING_DEVICE_ENABLE = yes
POINTING_DEVICE_DRIVER = pimoroni_trackball
