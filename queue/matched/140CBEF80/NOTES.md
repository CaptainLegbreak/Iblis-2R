# 0x140CBEF80

A mini-panel button tooltip (returned by value): the button text (+0xA90/+0xA98), then, unless the button command (table 0x1416B2D18 by index +0xA88) is 0x45, the "minipanelspecial" format applied to the key names (0x14015B830) of the command primary (slot 1) and secondary (slot 0) bindings from the 138-entry table 0x1419E95F0 (as in 0x14007A650), when bound (key not 0xFFFF). Paired with 93847 0x1414CD350.

The binding search is an index loop (gives the signed pointer compare).
