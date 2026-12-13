
## 2r-8hpw (claude), 2026-12-13 06:37:43

D2_ASSERT(pUnit); D2_ASSERT(pUnit->dwUnitType == 2); return pUnit->pObjectData->p10;
Only the order of the two assert blocks differs: the original puts the type assert's block first and the null assert's block second; ours the reverse.
Tried: if (pUnit) {type assert; return} then null assert; an inline getter holding the type assert; explicit if/else-if around each assert; C++17. All give the same layout.
