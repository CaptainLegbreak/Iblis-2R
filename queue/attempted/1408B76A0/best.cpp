struct Pages_1408B7750
{
    void* pUnknown00;
    unsigned int** ppFirst;     // 0x08
    unsigned int** ppLast;      // 0x10
};

struct Stack_1408B7750
{
    unsigned int* pData;
};

struct Object_1408B7750
{
    char aUnknown00[0x20];
    Stack_1408B7750* pStack;    // 0x20
    unsigned long long nCount;  // 0x28
    void* pUnknown30;
    Pages_1408B7750* pPages;    // 0x38
};

namespace
{
// The verified callee, kept in this unit so the compiler knows which registers it leaves alone, as LTCG did.
// 0x00000001408B7750
__declspec(noinline) bool sub_00000001408B7750(Object_1408B7750* pThis)
{
    unsigned int nHandle = pThis->pStack->pData[pThis->nCount - 1];
    unsigned long long nPage = (nHandle >> 8) & 0xFFF;
    if (nPage < (unsigned long long)(pThis->pPages->ppLast - pThis->pPages->ppFirst))
    {
        unsigned int* pEntries = pThis->pPages->ppFirst[nPage];
        if (pEntries && (pEntries[nHandle & 0xFF] & 0xFFFFF) != 0xFFFFF)
            return false;
    }
    return true;
}
}


struct Pair_1408B76A0
{
    unsigned long long nFirst;
    unsigned long long nSecond;

};

struct Range_1408B76A0
{
    Stack_1408B7750* pStack;
    unsigned long long nCount;

};

// An iterator over the handle stack; each 16-byte part is value-initialised on its own.
struct Iterator_1408B76A0
{
    Pair_1408B76A0 t00;                     // 0x00
    Pair_1408B76A0 t10;                     // 0x10, nSecond is the first index
    Range_1408B76A0 tRange;                 // 0x20
    void* pUnknown30;                       // 0x30
    Pages_1408B7750* pPages;                // 0x38

    Iterator_1408B76A0();
};

inline bool IsStale_1408B76A0(Iterator_1408B76A0* pThis)
{
    return sub_00000001408B7750((Object_1408B7750*)pThis);
}

// Builds an empty iterator, then steps back over stale handles (none, for an empty one).
// 0x00000001408B76A0
Iterator_1408B76A0::Iterator_1408B76A0() : t00(), t10(), tRange(), pUnknown30(), pPages()
{
    if (t10.nSecond != tRange.nCount)
    {
        unsigned int nHandle = tRange.pStack->pData[tRange.nCount - 1];
        unsigned long long nPage = (nHandle >> 8) & 0xFFF;
        if (nPage < (unsigned long long)(pPages->ppLast - pPages->ppFirst))
        {
            unsigned int* pEntries = pPages->ppFirst[nPage];
            if (pEntries && (pEntries[nHandle & 0xFF] & 0xFFFFF) != 0xFFFFF)
            {
                do
                {
                    --tRange.nCount;
                } while (t10.nSecond != tRange.nCount && !IsStale_1408B76A0(this));
            }
        }
    }
}
