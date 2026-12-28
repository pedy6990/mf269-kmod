// SPDX-License-Identifier: GPL-2.0-only
/* LED driver for the AW9106B on ZTE MF269 */
#include <linux/i2c.h>
#include <linux/leds.h>
#include <linux/module.h>

#define REG_ID      0x10
#define CHIP_ID     0x23
#define REG_MODE_P1 0x12
#define REG_MODE_P0 0x13
#define NUM_LEDS    4

static unsigned int level[NUM_LEDS] = { 128, 128, 128, 128 };
module_param_array(level, uint, NULL, 0644);
MODULE_PARM_DESC(level, "on-level 0..255: wifi blue,orange, network blue,orange");

static const struct {
	const char *name;
	u8 reg;
} info[NUM_LEDS] = {
	{ "mf269:blue:wifi",      0x20 },
	{ "mf269:orange:wifi",    0x21 },
	{ "mf269:blue:network",   0x23 },
	{ "mf269:orange:network", 0x24 },
};

struct mf269_led {
	struct led_classdev cdev;
	struct i2c_client *client;
	int index;
};

static int mf269_set(struct led_classdev *cdev, enum led_brightness value)
{
	struct mf269_led *led = container_of(cdev, struct mf269_led, cdev);
	u8 pwm = value ? min(level[led->index], 255U) : 0;

	return i2c_smbus_write_byte_data(led->client, info[led->index].reg, pwm);
}

static int mf269_probe(struct i2c_client *client)
{
	struct device *dev = &client->dev;
	struct mf269_led *leds;
	int i, ret;

	ret = i2c_smbus_read_byte_data(client, REG_ID);
	if (ret < 0)
		return ret;
	if (ret != CHIP_ID)
		return -ENODEV;

	ret = i2c_smbus_write_byte_data(client, REG_MODE_P1, 0xfe);
	if (ret)
		return ret;
	ret = i2c_smbus_write_byte_data(client, REG_MODE_P0, 0xf4);
	if (ret)
		return ret;

	leds = devm_kcalloc(dev, NUM_LEDS, sizeof(*leds), GFP_KERNEL);
	if (!leds)
		return -ENOMEM;

	for (i = 0; i < NUM_LEDS; i++) {
		leds[i].client = client;
		leds[i].index = i;
		leds[i].cdev.name = info[i].name;
		leds[i].cdev.max_brightness = 255;
		leds[i].cdev.brightness_set_blocking = mf269_set;

		ret = i2c_smbus_write_byte_data(client, info[i].reg, 0);
		if (ret)
			return ret;
		ret = devm_led_classdev_register(dev, &leds[i].cdev);
		if (ret)
			return ret;
	}
	return 0;
}

static const struct i2c_device_id mf269_id[] = {
	{ "mf269-aw9106b" },
	{ }
};
MODULE_DEVICE_TABLE(i2c, mf269_id);

static struct i2c_driver mf269_driver = {
	.driver = { .name = "leds-mf269" },
	.probe = mf269_probe,
	.id_table = mf269_id,
};
module_i2c_driver(mf269_driver);

MODULE_DESCRIPTION("ZTE MF269 AW9106B LED driver");
MODULE_LICENSE("GPL");
