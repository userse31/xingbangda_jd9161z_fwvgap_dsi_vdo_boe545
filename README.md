Reconstituted "xingbangda_jd9161z_fwvgap_dsi_vdo_boe545" LCM driver for the Stratus C5 Elite.

Oh my god that sucked ASS!

"Porting PostmarketOS would be easy" she thought. "Well I mean the LCM files are only ~20KiB and look really simple. Recreating it will be somewhat easy!" She thought.

_It was not easy._

Well.... In terms of decompilation it was easy:https://xdaforums.com/t/guide-mtk-arm-only-how-to-reverse-lcm-driver.4223027/. No real need to properly decompile things, merely grab the data structures and then shove them inside an existing .c file.

But if compiling a kernel involves **decompiling the stock kernel** that's a really bad sign of things to come. 

Especially when you get something like this: **params->dsi.data_format.format = LCM_DSI_FORMAT_RGB888|LCM_DSI_FORMAT_RGB666;**

That single line was spit out by Ghidra and cost me a good ~5 hours trying to figure out why I only got weird lines on the phone's screen. No crap it made weird useless lines, two different RGB formats were selected at the same time!

Anyway make sure to apply the patch files to mt65xx.h and mt65xx.c (both located in drivers/misc/mediatek/lcm/). Based off of halamix2's MT6739 kernel source: https://github.com/halamix2/linux-nokia-ant/tree/linux-4.14.186-hmd-3.13b

No I am not going to do the same for the phone's cameras. _Maybe_ the other three LCM drivers inside the phone if I'm feeling particularly self loathing in the future.
