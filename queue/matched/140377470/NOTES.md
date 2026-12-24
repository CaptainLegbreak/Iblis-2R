# 0x140377470 top up a unit's hit points and report a change

- Reads stat 6 (hit points) the same way as 0x14023A4B0 and 0x140414DB0, compares with the
  maximum from 0x14020FA50, and when lower sets stat 6 to the maximum and sets *pChanged.
- Then sets *pChanged when 0x140377370(unit) returns true. The first two arguments are unused.
- 0x1400DD5D0 is declared with the tree's Record_1400DD5D0* and cast to StatRecord* for 0x14020BB70.
