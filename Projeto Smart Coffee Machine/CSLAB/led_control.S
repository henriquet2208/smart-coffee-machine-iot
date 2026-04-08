# led_control.S

.literal GPIO_OUT_W1TC_REG, 0x3FF4400C        # clear PIN (LOW) [REGISTER addr]
.literal GPIO_NUM_2, (1<<2)                   # GPIO 2
.literal GPIO_NUM_4, (1<<4)                   # GPIO 4
.literal GPIO_OUT1_W1TS_REG, 0x3FF44008       # PIN (HIGH) [REGISTER addr]

.global led_green_off
.align 4
led_green_off:
  entry a1, 32

  l32r a14, GPIO_OUT_W1TC_REG
  l32r a15, GPIO_NUM_2
  s32i a15, a14, 0                          

  retw


# Function to turn the green LED on
.global led_green_on
.align 4
led_green_on:
  entry a1, 32

  l32r a14, GPIO_OUT1_W1TS_REG
  l32r a15, GPIO_NUM_2
  s32i a15, a14, 0                          

  retw

# Function to turn the green LED off
.global led_red_off
.align 4
led_red_off:
  entry a1, 32

  l32r a14, GPIO_OUT_W1TC_REG
  l32r a15, GPIO_NUM_4
  s32i a15, a14, 0                          

  retw

# Function to turn the red LED on
.global led_red_on
.align 4

led_red_on:
  entry a1, 32

  l32r a14, GPIO_OUT1_W1TS_REG
  l32r a15, GPIO_NUM_4
  s32i a15, a14, 0                         

  retw
