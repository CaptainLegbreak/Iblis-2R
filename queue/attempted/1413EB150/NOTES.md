
## 2r-l13k (claude-lane13), 2026-12-22 08:56:40Z

Drafted by lane 13's pblbs.py (tools/pbdecode.py for lite messages). One byte long: the image reads the child's default_instance_ once between the
size test and the loop (r15, saved only there), LTCG's loop-invariant motion over 0x1413E9C20, which it knew not to write it. Ours reads it
inside the loop (lb1), or in front of the size test when the read is written out before the loop.
