struct _RTL_SRWLOCK;
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

typedef unsigned long long size_t;
[[nodiscard]] inline void* __cdecl operator new(size_t _Size, void* _Where) noexcept { (void)_Size; return _Where; }

extern void** g_0000000141C1DCD0;   // 0x0000000141C1DCD0
using Allocate = void* (*)(void*, unsigned long long, unsigned long long);

struct Interface_141C1C470;
extern Interface_141C1C470* g_0000000141C1C470;     // 0x0000000141C1C470

class sub_0000000140819EF0
{
public:
    sub_0000000140819EF0();   // 0x0000000140819EF0

    sub_0000000140819EF0* m_pNext;  // +0x00
    sub_0000000140819EF0* m_pPrev;  // +0x08
};

struct ListHead_14093AEA0
{
    ListHead_14093AEA0* pNext;              // 0x00
    ListHead_14093AEA0* pPrev;              // 0x08

    ListHead_14093AEA0() { pNext = this; pPrev = this; }
};

struct Head_14093AEA0
{
    void* p00;                              // 0x00
    Interface_141C1C470* pDevice;           // 0x08
    Head_14093AEA0() { p00 = 0; pDevice = 0; }
};
struct Pool_14093AEA0
{
    Head_14093AEA0 tHead;                   // 0x00
    ListHead_14093AEA0 tFree;               // 0x10
    int n20;                                // 0x20
    sub_0000000140819EF0 aLists[3];         // 0x28
    int nKind;                              // 0x58
    int nBlockSize;                         // 0x5C
    int n60;                                // 0x60
    int nBlocks;                            // 0x64

    Pool_14093AEA0() : n20(0), nKind(2), nBlockSize(0), n60(0), nBlocks(0) { }
};

struct Element_14093B6C0
{
    bool bUsed;                             // 0x00
    Pool_14093AEA0* pPool;                  // 0x08
};
struct Array_14093B6C0
{
    Element_14093B6C0* pData;               // 0x00
    unsigned long long nCount;              // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
};
void sub_000000014093B610(Array_14093B6C0* pThis, unsigned long long nCapacity);   // 0x000000014093B610

struct Pools_14093AEA0
{
    _RTL_SRWLOCK* pLock;                    // 0x00
    Array_14093B6C0 aFirst;                 // 0x08
    Array_14093B6C0 aSecond;                // 0x20
};

inline Element_14093B6C0* begin(Array_14093B6C0& t) { return t.pData; }
inline Element_14093B6C0* end(Array_14093B6C0& t) { return t.pData + t.nCount; }

// Hands out a pool of the given kind: a free one when there is one, otherwise a new one that joins the list.
// 0x000000014093AEA0
Pool_14093AEA0* sub_000000014093AEA0(Pools_14093AEA0* pThis, int nKind)
{
    Array_14093B6C0& aPools = nKind == 1 ? pThis->aSecond : pThis->aFirst;
    AcquireSRWLockExclusive((_RTL_SRWLOCK*)pThis);
    Pool_14093AEA0* pPool;
    for (Element_14093B6C0* p = aPools.pData; p != aPools.pData + aPools.nCount; ++p)
    {
        if (!p->bUsed)
        {
            pPool = p->pPool;
            p->bUsed = true;
            goto done;
        }
    }
    pPool = new (((Allocate)g_0000000141C1DCD0[1])(&g_0000000141C1DCD0, sizeof(Pool_14093AEA0), 8)) Pool_14093AEA0;
    pPool->tHead.pDevice = g_0000000141C1C470;
    pPool->nBlockSize = nKind == 1 ? 0x180000 : 0x800000;
    pPool->nBlocks = nKind == 1 ? 8 : 10;
    {
        if (aPools.nCount == aPools.nCapacity)
            sub_000000014093B610(&aPools, aPools.nCapacity + 1);
        Element_14093B6C0* pEntry = &aPools.pData[aPools.nCount];
        pEntry->bUsed = true;
        pEntry->pPool = pPool;
        ++aPools.nCount;
    }
done:
    ReleaseSRWLockExclusive((_RTL_SRWLOCK*)pThis);
    return pPool;
}
