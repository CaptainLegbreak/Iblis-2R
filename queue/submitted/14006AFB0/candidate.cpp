// Frees every unit in the first two unit hash tables.
struct UnitHashTable_140067470
{
    void* apFirst[128];                     // by the low seven bits of the id
};
extern UnitHashTable_140067470 g_0000000141DCF310[];   // 0x0000000141DCF310

void sub_000000014006E320(void* pObject);   // 0x000000014006E320

struct Unit_14006AFB0
{
    char _unk0x00[0x158];
    Unit_14006AFB0* pListNext;              // 0x158
};

inline void FreeTable_14006AFB0(UnitHashTable_140067470* pTable)
{
    for (int i = 0; i < 128; ++i)
    {
        Unit_14006AFB0* pUnit = (Unit_14006AFB0*)pTable->apFirst[i];
        while (pUnit)
        {
            Unit_14006AFB0* pNext = pUnit->pListNext;
            sub_000000014006E320(pUnit);
            pUnit = pNext;
        }
    }
}

// 0x000000014006AFB0
void sub_000000014006AFB0()
{
    FreeTable_14006AFB0(&g_0000000141DCF310[0]);
    FreeTable_14006AFB0(&g_0000000141DCF310[1]);
}
