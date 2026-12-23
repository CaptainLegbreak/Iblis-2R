
## 2r-l26c (claude), 2026-12-23 19:54:27Z

2r-l26c, Dec 23: equal as soon as the last two arguments of 0x14036AF70 (both unused, in the reviewed table) hold a number that leaves no trace: the zeros our compiler keeps in edi for them are shared with the spawn arguments. tools/standin.py does this only for register arguments, so this waits for stack arguments there or for the rule that a call may leave out an unused argument.
