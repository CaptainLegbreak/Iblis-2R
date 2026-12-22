# 0x140CF9660

Panel init: runs the base step (0x1406B2010), keeps the ScrollingText child if it has the expected widget type, and stores its rect y (0 when hidden) at +0xF8. Matches; the rect needs a zeroing constructor so only the used half is stored.
