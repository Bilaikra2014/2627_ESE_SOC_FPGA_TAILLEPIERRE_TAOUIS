savedcmd_led_mod.mod := printf '%s\n'   led_mod.o | awk '!x[$$0]++ { print("./"$$0) }' > led_mod.mod
