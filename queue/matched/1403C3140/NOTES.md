# 0x1403C3140 top up a unit's hit points and report a change

- Reads stat 6 (hit points) the same way as 0x140281450 and 0x140460530, compares with the
  maximum from 0x140256210, and when lower sets stat 6 to the maximum and sets *pChanged.
- Then sets *pChanged when 0x1403C3040(unit) returns true. The first two arguments are unused.
- 0x1400F94C0 is declared with the tree's Record_1400F94C0* and cast to StatRecord* for 0x140250F10.
