
## 2r-8hy5 (claude), 2026-12-14 13:01:25

140CB9610: sets the label string (sub_140069E00 with this+0x938/+0x940), calls the embedded widget's (+0x558) slot 1,
then copies the widget entry's two ints (from pSource->sub_140667940() when bUseSource at +0x5AA, else the
stored entry at +0x5C8; the same widget layout as 1401EEFF0) into this+0x78/+0x7C. Open: the original copies only
the two ints from the call temp (0x40 frame, two 16-byte locals) and stores +0x7C before +0x78 with the low int
kept in r8d; if/else assignment, ternary and named-getter forms all give a whole movups copy and a 0x30 frame.
