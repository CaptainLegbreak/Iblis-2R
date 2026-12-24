extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)
// non-original: a load that keeps its place, as an atomic load does.
template<class T> __forceinline T Load_1405D5800(const T& value) { _ReadWriteBarrier(); return value; }
struct Index_1404C7FE0
{
    char unk0x00[0x08];
    unsigned int** pPagesBegin;   // 0x08
    unsigned int** pPagesEnd;     // 0x10
};

struct Pool_1404C7FE0
{
    char unk0x00[0x20];
    Index_1404C7FE0* pIndex;      // 0x20
};

struct Registry_1404C7FE0
{
    Pool_1404C7FE0* pPoolsBegin;  // 0x00
    Pool_1404C7FE0* pPoolsEnd;    // 0x08
};

int sub_000000014054AA40();   // 0x000000014054AA40
int sub_0000000140178190();   // 0x0000000140178190

inline Index_1404C7FE0* REGISTRY_FindIndex(const Registry_1404C7FE0* pRegistry, unsigned long long nType)
{
    if (nType < (unsigned long long)(pRegistry->pPoolsEnd - pRegistry->pPoolsBegin))
    {
        Index_1404C7FE0* pIndex = pRegistry->pPoolsBegin[nType].pIndex;
        if (pIndex)
            return pIndex;
    }
    return nullptr;
}

__forceinline bool INDEX_Contains(const Index_1404C7FE0* pIndex, unsigned int nHandle)
{
    const unsigned long long nPage = (nHandle >> 8) & 0xFFF;
    if (nPage < (unsigned long long)(pIndex->pPagesEnd - pIndex->pPagesBegin))
    {
        const unsigned int* pSlots = Load_1405D5800(pIndex->pPagesBegin[nPage]);
        if (pSlots && (pSlots[nHandle & 0xFF] & 0xFFFFF) != 0xFFFFF)
            return true;
    }
    return false;
}

// Returns whether the handle has a live slot in the pools of both types (0x14054AA40's and 0x140178190's).
// 0x00000001405D5800
bool sub_00000001405D5800(Registry_1404C7FE0* pRegistry, unsigned int nHandle)
{
    const Index_1404C7FE0* pFirst = REGISTRY_FindIndex(pRegistry, (unsigned int)sub_000000014054AA40());
    const Index_1404C7FE0* pSecond = REGISTRY_FindIndex(pRegistry, (unsigned int)sub_0000000140178190());
    return pSecond && INDEX_Contains(pSecond, nHandle) && pFirst && INDEX_Contains(pFirst, nHandle);
}
