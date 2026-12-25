struct UnitHashTable_140067470;
struct Unit;
Unit* sub_0000000140067470(UnitHashTable_140067470* pTable, unsigned int nBucket, int nUnitId, int nUnitType);   // 0x0000000140067470
// iblis: differs the image passes the table and the bucket as well (see any call); the other declaration is 95032's
extern UnitHashTable_140067470 g_0000000141DD1710;   // 0x0000000141DD1710

// Finds the missile with the given id.
// 0x00000001401BED10
Unit* sub_00000001401BED10(void* pThis, const int* pUnitId)
{
    const int nUnitId = *pUnitId;
    return sub_0000000140067470(&g_0000000141DD1710, nUnitId & 0x7F, nUnitId, 3);
}
