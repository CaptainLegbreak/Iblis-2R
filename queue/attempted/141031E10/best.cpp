extern unsigned int g_0000000141D38140;   // 0x0000000141D38140

struct Value_141031E10
{
    unsigned int nLow;
    unsigned int nHigh;

    Value_141031E10() : nLow(0), nHigh(0) {}
};

struct Entry_141031E10
{
    unsigned int nUnknown00;        // 0x00
    unsigned int nInfo;             // 0x04  low word: stride, high word: pool
};

struct Registry_141031E10
{
    char pad00[0x28];
    Entry_141031E10** ppPages;      // 0x28
};

struct Slot_141031E10
{
    char* pData;                    // 0x00
    int nUnknown08;                 // 0x08
    unsigned int nType;             // 0x0C
    unsigned long long nUnknown10;  // 0x10
};

struct Pool_141031E10
{
    char pad00[0x28];
    Slot_141031E10* pSlots;         // 0x28
};

struct Pools_141031E10
{
    char pad00[0x38];
    Pool_141031E10** ppPools;       // 0x38
};

struct View_141031E10
{
    char* pData;
    unsigned int nType;
};

inline View_141031E10 GetView_141031E10(unsigned int nEntity, Pool_141031E10** ppPools, unsigned int nPool)
{
    View_141031E10 tView;
    if (nEntity != g_0000000141D38140)
    {
        Slot_141031E10* pSlot = &ppPools[nPool]->pSlots[nEntity];
        if (pSlot->pData != nullptr && pSlot->nType - 1 > 6 && pSlot->nUnknown08 != 0)
        {
            tView.pData = pSlot->pData;
            tView.nType = pSlot->nType;
            return tView;
        }
    }
    tView.pData = nullptr;
    tView.nType = 0;
    return tView;
}

inline Value_141031E10 GetValue_141031E10(unsigned int nEntity, Registry_141031E10* pRegistry, unsigned int nId, Pools_141031E10* pPools)
{
    if (nId == g_0000000141D38140)
    {
        return Value_141031E10();
    }
    unsigned int nInfo = pRegistry->ppPages[nId >> 7][nId & 0x7F].nInfo;
    unsigned int nStride = (unsigned short)nInfo;
    unsigned int nPool = nInfo >> 16;
    View_141031E10 tView = GetView_141031E10(nEntity, pPools->ppPools, nPool);
    return *(Value_141031E10*)(tView.pData + tView.nType * nStride);
}

// 0x141031E10
void sub_0000000141031E10(unsigned int nEntity, Registry_141031E10* pRegistry, unsigned int nId, Pools_141031E10* pPools, Value_141031E10* pOut)
{
    *pOut = GetValue_141031E10(nEntity, pRegistry, nId, pPools);
}
