# 0x140441490

Returns GetFlag(pUnit) == 0, where an inline GetFlag wraps 'if (pUnit) { switch (type) { case 0: case 1: case 3: ... return flags & 0x400000; } } return 0;'. The switch gives the original's 'test; sub 1; cmp 2' test. An early 'if (!pUnit) return 0;' moves the unit into rdx (an extra mov), and an || chain or a flag local changes the layout. Version table through DATATBLS_GetDataTables as in 0x1401B7560.
