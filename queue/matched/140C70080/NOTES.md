# 0x140C70080

Panel opening: calls 0x140605FC0; when the owner (+0x1B8) is set, posts a small-buffer callable running 0x1402DCD20 to the owner queue at +0x9F8 (same callable as 0x140C70C80); refreshes the panel (0x140C62290); then, when both the list (+0x1B0) and the source (+0x1A8) are set, reloads the lines from the source and fills the list, as in 0x140C4DD00, passing mode 0 explicitly.
