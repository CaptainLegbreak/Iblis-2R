extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)
// non-original: a load that keeps its place, as an atomic load does.
template<class T> __forceinline T Load_140645170(const T& value) { _ReadWriteBarrier(); return value; }
struct Index_140536880
{
    char unk0x00[0x08];
    unsigned int** pPagesBegin;   // 0x08
    unsigned int** pPagesEnd;     // 0x10
};

struct Pool_140536880
{
    char unk0x00[0x20];
    Index_140536880* pIndex;      // 0x20
};

struct Registry_140536880
{
    Pool_140536880* pPoolsBegin;  // 0x00
    Pool_140536880* pPoolsEnd;    // 0x08
};

int sub_00000001405B9510();   // 0x00000001405B9510
int sub_00000001401B5AE0();   // 0x00000001401B5AE0

inline Index_140536880* REGISTRY_FindIndex(const Registry_140536880* pRegistry, unsigned long long nType)
{
    if (nType < (unsigned long long)(pRegistry->pPoolsEnd - pRegistry->pPoolsBegin))
    {
        Index_140536880* pIndex = pRegistry->pPoolsBegin[nType].pIndex;
        if (pIndex)
            return pIndex;
    }
    return nullptr;
}

__forceinline bool INDEX_Contains(const Index_140536880* pIndex, unsigned int nHandle)
{
    const unsigned long long nPage = (nHandle >> 8) & 0xFFF;
    if (nPage < (unsigned long long)(pIndex->pPagesEnd - pIndex->pPagesBegin))
    {
        const unsigned int* pSlots = Load_140645170(pIndex->pPagesBegin[nPage]);
        if (pSlots && (pSlots[nHandle & 0xFF] & 0xFFFFF) != 0xFFFFF)
            return true;
    }
    return false;
}

// Returns whether the handle has a live slot in the pools of both types (0x1405B9510's and 0x1401B5AE0's).
// 0x0000000140645170
bool sub_0000000140645170(Registry_140536880* pRegistry, unsigned int nHandle)
{
    const Index_140536880* pFirst = REGISTRY_FindIndex(pRegistry, (unsigned int)sub_00000001405B9510());
    const Index_140536880* pSecond = REGISTRY_FindIndex(pRegistry, (unsigned int)sub_00000001401B5AE0());
    return pSecond && INDEX_Contains(pSecond, nHandle) && pFirst && INDEX_Contains(pFirst, nHandle);
}
