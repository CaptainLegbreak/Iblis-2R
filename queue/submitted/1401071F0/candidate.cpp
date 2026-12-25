struct Entry_1401071F0
{
    int nType;                      // 0x00
    int pad_0004;                   // 0x04
    int nId;                        // 0x08
};

struct Unit;
struct Unit_140067500;
Unit* sub_0000000140067500(Unit_140067500* pUnit);   // 0x0000000140067500
// Known code of a callee: like the image's link step, the compiler then knows which registers it leaves alone.
struct OwnerRecord_1400F5790
{
    int n00;
    int nType;                              // 0x04
    int nUnitId;                            // 0x08
    int nOwnerId;                           // 0x0C
    char a10[0x20];
    OwnerRecord_1400F5790* pNext;           // 0x30
};
struct sub_0000000140C6D100_Link;
extern sub_0000000140C6D100_Link* g_0000000141DEAAD0;   // 0x0000000141DEAAD0

// 0x00000001400F5790
static __declspec(noinline) OwnerRecord_1400F5790* sub_00000001400F5790(int nUnitId)
{
    for (OwnerRecord_1400F5790* pRecord = reinterpret_cast<OwnerRecord_1400F5790*>(g_0000000141DEAAD0); pRecord; pRecord = pRecord->pNext)
    {
        if (pRecord->nUnitId == nUnitId)
            return pRecord;
    }
    return nullptr;
}

inline int CLIENT_GetOwnerId(int nUnitId)
{
    const OwnerRecord_1400F5790* pRecord = sub_00000001400F5790(nUnitId);
    return pRecord ? pRecord->nOwnerId : -1;
}

// 0x00000001401071F0
int sub_00000001401071F0(void* pObject, Entry_1401071F0* pEntry)
{
    if (pEntry)
    {
        Entry_1401071F0* pFound = (Entry_1401071F0*)sub_0000000140067500((Unit_140067500*)pObject);
        if (pFound)
        {
            if (pFound->nType != 0 || pEntry->nType != 1 || CLIENT_GetOwnerId(pEntry->nId) != pFound->nId)
            {
                return 0;
            }
        }
    }
    return 1;
}
