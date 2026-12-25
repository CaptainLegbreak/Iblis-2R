// Frees every unit in the first two unit hash tables.
struct UnitHashTable_140067470
{
    void* apFirst[128];                     // by the low seven bits of the id
};
extern UnitHashTable_140067470 g_0000000141DCF310[];   // 0x0000000141DCF310
struct sub_000000014006DF60_Object;
void sub_000000014006DF60(sub_000000014006DF60_Object* pObject);   // 0x000000014006DF60

struct Unit_14006A780
{
    char _unk0x00[0x158];
    Unit_14006A780* pListNext;              // 0x158
};

inline void FreeTable_14006A780(UnitHashTable_140067470* pTable)
{
    for (int i = 0; i < 128; ++i)
    {
        Unit_14006A780* pUnit = (Unit_14006A780*)pTable->apFirst[i];
        while (pUnit)
        {
            Unit_14006A780* pNext = pUnit->pListNext;
            sub_000000014006DF60((sub_000000014006DF60_Object*)pUnit);
            pUnit = pNext;
        }
    }
}

// 0x000000014006A780
void sub_000000014006A780()
{
    FreeTable_14006A780(&g_0000000141DCF310[0]);
    FreeTable_14006A780(&g_0000000141DCF310[1]);
}
