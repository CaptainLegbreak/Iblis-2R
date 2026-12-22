# 0x140CF0BC0

Panel opening: calls 0x140675870; when the owner (+0x1B8) is set, posts a small-buffer callable running 0x140326210 to the owner queue at +0x9F8 (same callable as 0x140CF17B0); refreshes the panel (0x140CE2C50); then, when both the list (+0x1B0) and the source (+0x1A8) are set, reloads the lines from the source and fills the list, as in 0x140CC8F10, passing mode 0 explicitly.
