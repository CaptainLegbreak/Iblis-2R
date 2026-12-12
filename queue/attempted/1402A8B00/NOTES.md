
## 2r-uct3 (claude), 2026-12-12 23:39:53

Shape: pGrid = pEvent->pGrid; pGrid->nState = 0; pGrid->nId = pEvent->nId; pass {pGrid->nX, pGrid->nY} as a 4-byte struct by value to sub_00000001402D5790(pGrid, cell); return 1.
Only difference: the original computes lea r8, [r9+0xC8] first and stores through r8 (3 bytes longer). Taking the field's address into a local or an inline store helper is folded away here. Everything else matches.
