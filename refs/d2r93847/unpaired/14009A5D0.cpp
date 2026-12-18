// iblis: std:c++17
// CUnit.cpp: finds the unit in the client's hash table for its type (128 buckets per type, keyed by id & 0x7F).
// From Iblis-Codex's CUNIT_FindClientUnit (Source/D2Client/UNIT/CUnit.cpp); D2R's lookup takes (table, hash, id, type).

struct D2UnitStrc;

typedef D2UnitStrc* D2UnitHashTable[128];
extern D2UnitHashTable g_0000000142A23910[2];   // 0x0000000142A23910
D2UnitStrc* sub_000000014009F270(D2UnitStrc** ppTable, unsigned int nHash, unsigned int nUnitId, long long nUnitType);   // 0x000000014009F270

static __forceinline D2UnitStrc** CUNIT_GetClientHashTable(int nUnitType)
{
    return g_0000000142A23910[nUnitType];
}

// 0x000000014009A5D0
D2UnitStrc* sub_000000014009A5D0_FindUnit(unsigned int nUnitId, int nUnitType)
{
    return sub_000000014009F270(CUNIT_GetClientHashTable(nUnitType), nUnitId & 0x7F, nUnitId, nUnitType);
}
