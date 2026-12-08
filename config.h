#define t_background_color (CHSV(90, 230, 120))
#define LEDs_per_strip (150)

#define strips_per_bus (3)
#define LEDs_per_bus (LEDs_per_strip * strips_per_bus)
#define brightness_scalar (155)

#define LED_max_volts (5)
#define LED_max_amps (2500)

#define starting_pin 16

#define num_busses (3)
#define bus_width (strips_per_bus * 2)
#define tree_width (bus_width * num_busses)
#define tree_height (LEDs_per_strip / 2)
