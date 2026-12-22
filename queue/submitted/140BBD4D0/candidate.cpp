// 0x0000000140BBD4D0  updates a counter from a tagged header word stored before an item
#include <atomic>
// Holds one value (a tagged pointer or state in the original).
template <class T> struct OneMember { T v; };

union sub_0000000140BBD4D0_Header
{
    unsigned long long nValue;
    std::atomic<unsigned int> nLow;
};

struct sub_0000000140BBD4D0_Counter
{
    int nState;     // 0x00
    int nCount;     // 0x04
};

// 0x0000000140BBD4D0
void sub_0000000140BBD4D0(OneMember<void*> pItem, unsigned long long nKey, void* pUnused, sub_0000000140BBD4D0_Counter* pCounter)
{
    const sub_0000000140BBD4D0_Header* pHeader = reinterpret_cast<const sub_0000000140BBD4D0_Header*>(pItem.v) - 1;
    unsigned long long nHeader = pHeader->nValue;
    OneMember<int> nPrevious = { pCounter->nState };
    unsigned int nLow = pHeader->nLow.load(std::memory_order_relaxed);
    int nSecond = ((unsigned int)nHeader >> 1) & 1;
    pCounter->nState = nLow & 1;
    int nAdjust = nPrevious.v != nSecond ? -1 : 0;
    int nMiss = nAdjust - 1;
    pCounter->nCount += nKey == (nHeader & ~3ull) ? nAdjust : nMiss;
}
