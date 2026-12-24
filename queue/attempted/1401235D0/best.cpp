typedef unsigned char uint8_t;

struct Unit
{
    int nUnk00;                             // 0x000
    int nOwnerClass;                        // 0x004
    char pad08[0x1BD - 0x08];
    unsigned char tableIndex;               // 0x1BD
};

struct Record_1401B7560
{
    char aData[0x2EC];
};

struct AllocatorObject_1400D6190;
struct GrowArray_1400D6190
{
    unsigned int* pData;                           // 0x00
    unsigned long long nCount;                     // 0x08
    unsigned long long nCapacity : 63;             // 0x10
    unsigned long long bFlag : 1;
};

struct Registry_1400BD800
{
    char unk0x000[0xB40];
    GrowArray_1400D6190 aClasses;           // 0xB40
};

// One entry of the 32-slot table: the record id it refers to, or -1.
struct Slot_1401235D0
{
    int nId;                                // 0x00
    char unk0x04[0x18];
};

extern int g_PlayerIndex;   // 0x0000000141DD2314
extern Slot_1401235D0 g_0000000141D23270[32];   // 0x0000000141D23270

Unit* sub_000000014006B290(int);   // 0x000000014006B290
Record_1401B7560* sub_0000000140067390(uint8_t nVersion, int nId);   // 0x0000000140067390
Registry_1400BD800* sub_00000001400BD800();   // 0x00000001400BD800
void sub_00000001400D60E0(GrowArray_1400D6190* pArray, unsigned long long nMinimum);   // 0x00000001400D60E0

inline void PushBack_1401235D0(GrowArray_1400D6190* pArray, const unsigned int& nValue)
{
    long long nIndex = &nValue - pArray->pData;
    if (pArray->nCount == pArray->nCapacity)
        sub_00000001400D60E0(pArray, pArray->nCapacity + 1);
    unsigned int* pDest = &pArray->pData[pArray->nCount];
    const unsigned int* pSource = (unsigned long long)nIndex < pArray->nCount ? &pArray->pData[nIndex] : &nValue;
    *pDest = *pSource;
    ++pArray->nCount;
}

// Rebuilds the list of classes, other than the player's own, that the filled table slots refer to.
// 0x00000001401235D0
void sub_00000001401235D0()
{
    Unit* pPlayer = sub_000000014006B290(g_PlayerIndex);
    if (!pPlayer)
        return;
    uint8_t nVersion = pPlayer->tableIndex;
    int nOwnClass = pPlayer->nOwnerClass;
    Registry_1400BD800* pRegistry = sub_00000001400BD800();
    pRegistry->aClasses.nCount = 0;
    for (unsigned int i = 0; i < 32; ++i)
    {
        if (g_0000000141D23270[i].nId == -1)
            continue;
        int nClass = (signed char)sub_0000000140067390(nVersion, g_0000000141D23270[i].nId)->aData[0x2C];
        if (nClass == -1 || nOwnClass == nClass)
            continue;
        GrowArray_1400D6190* pArray = &pRegistry->aClasses;
        unsigned int nValue = nClass;
        unsigned int* p = pArray->pData;
        unsigned int* pEnd = pArray->pData + pArray->nCount;
        for (; p != pEnd; ++p)
        {
            if (*p == nValue)
                break;
        }
        if (p == pArray->pData + pArray->nCount)
            PushBack_1401235D0(pArray, nValue);
    }
}
