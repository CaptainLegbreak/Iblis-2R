// Hands every unit in eight of the unit hash tables to a second function that ends it.
struct UnitHashTable_140067470
{
    void* apFirst[128];                     // by the low seven bits of the id
};
extern UnitHashTable_140067470 g_0000000141DCF310[];   // 0x0000000141DCF310
struct D2UnitStrc;
void sub_00000001400B3F70(D2UnitStrc* pObject);   // 0x00000001400B3F70

struct Unit_14006A590
{
    char _unk0x00[0x158];
    Unit_14006A590* pListNext;              // 0x158
};

inline void FreeTable_14006A590(UnitHashTable_140067470* pTable)
{
    for (int i = 0; i < 128; ++i)
    {
        Unit_14006A590* pUnit = (Unit_14006A590*)pTable->apFirst[i];
        while (pUnit)
        {
            Unit_14006A590* pNext = pUnit->pListNext;
            sub_00000001400B3F70((D2UnitStrc*)pUnit);
            pUnit = pNext;
        }
    }
}

// 0x000000014006A590
void sub_000000014006A590()
{
    FreeTable_14006A590(&g_0000000141DCF310[3]);
    FreeTable_14006A590(&g_0000000141DCF310[9]);
    FreeTable_14006A590(&g_0000000141DCF310[8]);
    FreeTable_14006A590(&g_0000000141DCF310[0]);
    FreeTable_14006A590(&g_0000000141DCF310[1]);
    FreeTable_14006A590(&g_0000000141DCF310[2]);
    FreeTable_14006A590(&g_0000000141DCF310[4]);
    FreeTable_14006A590(&g_0000000141DCF310[7]);
}
