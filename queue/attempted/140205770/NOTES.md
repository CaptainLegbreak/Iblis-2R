
## 2r-8osc (claude), 2026-12-22 12:45:37Z

Source: 93847's 14028D5F0 with retail differences settled: the skill-row and count asserts are gone, the state masks sit at +0x340/+0x348 of the data tables,
the mask test is 0x14029D720 (a call), the second GetDataSet has no assert. Everything after the first loop is equal but for stack slots.
Tried for the first loop: table by index, by reference, by pointer, copied per element; the stat ids in locals; the unused fifth parameter as the counter;
the stat getter forceinline, with the layered id computed first, with one joined test.
