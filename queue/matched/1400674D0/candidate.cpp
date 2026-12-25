struct Unit;
struct UnitHashTable_140067470
{
    Unit* apBuckets[0x80];
};
Unit* sub_0000000140067470(UnitHashTable_140067470* pTable, unsigned int nBucket, int nUnitId, int nUnitType);   // 0x0000000140067470
// iblis: differs the image passes the table and the bucket as well (see any call); the other declaration is 95032's
extern UnitHashTable_140067470 g_0000000141DCF310[];   // 0x0000000141DCF310

// Finds the unit of the given type with the given id.
// 0x00000001400674D0
Unit* sub_00000001400674D0(int nUnitId, int nUnitType)
{
    return sub_0000000140067470(&g_0000000141DCF310[nUnitType], nUnitId & 0x7F, nUnitId, nUnitType);
}
