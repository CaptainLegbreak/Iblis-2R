# 0x140659F20

Channel panel toggle: flips the toggle (two virtual setters and 0x14060C1B0 on the current channel); when it turns on, rebuilds the list (0x140659AF0), scrolls ChannelsScrollController to the top and, with the flag g_0000000141DCF25F set, selects the first channel; when it turns off, reselects the current one. Matches; the channel key at +0x544 needs pack(4).
