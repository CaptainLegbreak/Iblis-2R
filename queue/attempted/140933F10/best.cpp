// iblis: std:c++17
#include <atomic>
struct _RTL_CRITICAL_SECTION { char aData[0x28]; };
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(_RTL_CRITICAL_SECTION* pSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(_RTL_CRITICAL_SECTION* pSection);

typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030

struct Element_140933F10
{
    char aData[0x4B0];

    void Reset();   // 0x0000000140929CE0
    ~Element_140933F10();   // 0x0000000140929A90
};

// Three elements and a mark for each that is in use; the room for both follows the head.
struct Pool_140933F10
{
    Element_140933F10* pElements;           // 0x00
    unsigned long long nElements;           // 0x08
    std::atomic<int>* pUsed;                // 0x10
    unsigned long long n18;                 // 0x18
    char aUsed[3 * 4 + 3];                  // 0x20
    char aElements[3 * 0x4B0 + 7];          // 0x2F

    __forceinline void Release(Element_140933F10*& pElement)
    {
        if (pElement)
        {
            Free(pElement);
            pElement = nullptr;
        }
    }
    __forceinline void Free(Element_140933F10* pElement)
    {
        pElement->Reset();
        const unsigned int nIndex = (unsigned int)(pElement - pElements);
        pUsed[nIndex].exchange(0);
    }
    __forceinline ~Pool_140933F10()
    {
        Element_140933F10* pElement = reinterpret_cast<Element_140933F10*>(((unsigned long long)aElements + 7) & ~7ull);
        for (int i = 0; i < 3; ++i, ++pElement)
            pElement->~Element_140933F10();
        std::atomic<int>* pMark = reinterpret_cast<std::atomic<int>*>(((unsigned long long)aUsed + 3) & ~3ull);
        for (int i = 0; i < 3; ++i, ++pMark)
            pMark->load(std::memory_order_relaxed);
    }
};

inline void Delete_140933F10(Pool_140933F10* pPool)
{
    if (!pPool)
        return;
    pPool->~Pool_140933F10();
    if (g_0000000141DE7278)
        g_0000000141DE7278(pPool, 0);
    else
        sub_00000001407E3030(pPool, 0);
}

struct Owner_140933F10
{
    char unk0x00[0x18];
    Pool_140933F10* pPool;                  // 0x18
    Element_140933F10* pFirst;              // 0x20
    Element_140933F10* pSecond;             // 0x28
    _RTL_CRITICAL_SECTION tSection;         // 0x30
    char unk0x58[0x90 - 0x58];
    bool bBusy;                             // 0x90
};

// Gives both elements back to the pool, then does away with the pool.
// 0x0000000140933F10
void sub_0000000140933F10(Owner_140933F10* pThis)
{
    if (!pThis->pPool)
        return;
    pThis->pPool->Release(pThis->pFirst);
    EnterCriticalSection(&pThis->tSection);
    if (Element_140933F10* const pSecond = pThis->pSecond)
    {
        pThis->pPool->Free(pSecond);
        pThis->pSecond = nullptr;
    }
    LeaveCriticalSection(&pThis->tSection);
    pThis->bBusy = false;
    Delete_140933F10(pThis->pPool);
    pThis->pPool = nullptr;
}
