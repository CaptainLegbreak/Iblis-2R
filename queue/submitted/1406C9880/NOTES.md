# 0x1406C9880

Channel panel toggle: flips the toggle (two virtual setters and 0x14067BB50 on the current channel); when it turns on, rebuilds the list (0x1406C9450), scrolls ChannelsScrollController to the top and, with the flag g_0000000141EBE4B7 set, selects the first channel; when it turns off, reselects the current one. Matches; the channel key at +0x544 needs pack(4).
