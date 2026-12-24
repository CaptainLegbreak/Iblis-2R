// iblis: std:c++17
#include <atomic>
struct _RTL_CRITICAL_SECTION { char aData[0x28]; };
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(_RTL_CRITICAL_SECTION* pSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(_RTL_CRITICAL_SECTION* pSection);

typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10

struct Element_1408C26A0
{
    char aData[0x4B0];

    void Reset();   // 0x00000001408B8710
    ~Element_1408C26A0();   // 0x00000001408B84C0
};

// Three elements and a mark for each that is in use; the room for both follows the head.
struct Pool_1408C26A0
{
    Element_1408C26A0* pElements;           // 0x00
    unsigned long long nElements;           // 0x08
    std::atomic<int>* pUsed;                // 0x10
    unsigned long long n18;                 // 0x18
    char aUsed[3 * 4 + 3];                  // 0x20
    char aElements[3 * 0x4B0 + 7];          // 0x2F

    __forceinline void Release(Element_1408C26A0*& pElement)
    {
        if (pElement)
        {
            Free(pElement);
            pElement = nullptr;
        }
    }
    __forceinline void Free(Element_1408C26A0* pElement)
    {
        pElement->Reset();
        const unsigned int nIndex = (unsigned int)(pElement - pElements);
        pUsed[nIndex].exchange(0);
    }
    __forceinline ~Pool_1408C26A0()
    {
        Element_1408C26A0* pElement = reinterpret_cast<Element_1408C26A0*>(((unsigned long long)aElements + 7) & ~7ull);
        for (int i = 0; i < 3; ++i, ++pElement)
            pElement->~Element_1408C26A0();
        std::atomic<int>* pMark = reinterpret_cast<std::atomic<int>*>(((unsigned long long)aUsed + 3) & ~3ull);
        for (int i = 0; i < 3; ++i, ++pMark)
            pMark->load(std::memory_order_relaxed);
    }
};

inline void Delete_1408C26A0(Pool_1408C26A0* pPool)
{
    if (!pPool)
        return;
    pPool->~Pool_1408C26A0();
    if (g_0000000141CF8068)
        g_0000000141CF8068(pPool, 0);
    else
        sub_0000000140771F10(pPool, 0);
}

struct Owner_1408C26A0
{
    char unk0x00[0x18];
    Pool_1408C26A0* pPool;                  // 0x18
    Element_1408C26A0* pFirst;              // 0x20
    Element_1408C26A0* pSecond;             // 0x28
    _RTL_CRITICAL_SECTION tSection;         // 0x30
    char unk0x58[0x90 - 0x58];
    bool bBusy;                             // 0x90
};

// Gives both elements back to the pool, then does away with the pool.
// 0x00000001408C26A0
void sub_00000001408C26A0(Owner_1408C26A0* pThis)
{
    if (!pThis->pPool)
        return;
    pThis->pPool->Release(pThis->pFirst);
    EnterCriticalSection(&pThis->tSection);
    if (Element_1408C26A0* const pSecond = pThis->pSecond)
    {
        pThis->pPool->Free(pSecond);
        pThis->pSecond = nullptr;
    }
    LeaveCriticalSection(&pThis->tSection);
    pThis->bBusy = false;
    Delete_1408C26A0(pThis->pPool);
    pThis->pPool = nullptr;
}
