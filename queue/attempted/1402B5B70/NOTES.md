
## 2r-8hy5 (claude), 2026-12-14 18:32:19

# 0x1402B5B70
Finds the first record (0x150 bytes, table at data tables +0x558, count +0x560) with nMin(+0x14C) <= nValue <= nMax(+0x14E) and type(+0) == (bFlag ? 100 : 0); null otherwise. Uses DATATBLS_GetDataTables(nVersion) from 14025BCE0. With a pResult local and break, all instructions are present but scheduled differently around the data-tables slot load (and the LTCG-dropped assert argument). Store scheduling.
