struct UnitHashTable_140067470;
struct Unit;
Unit* sub_0000000140067470(UnitHashTable_140067470* pTable, unsigned int nBucket, int nUnitId, int nUnitType);   // 0x0000000140067470
// iblis: differs the image passes the table and the bucket as well (see any call); the other declaration is 95032's
extern unsigned int g_0000000141C79000[8];   // 0x0000000141C79000
extern UnitHashTable_140067470 g_0000000141DCF310[];   // 0x0000000141DCF310

// The player in one of the eight places, or null when the place is empty.
// 0x000000014006B290
Unit* sub_000000014006B290(unsigned int nPlace)
{
    if (nPlace >= 8)
        return nullptr;
    const int nUnitId = g_0000000141C79000[nPlace];
    if (nUnitId == -1)
        return nullptr;
    return sub_0000000140067470(g_0000000141DCF310, nUnitId & 0x7F, nUnitId, 0);
}
