struct _RTL_SRWLOCK
{
    void* Ptr;
};

extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

struct Registry_1405DB530;

void* sub_0000000140B43680(Registry_1405DB530* pRegistry, unsigned long long nAlign, unsigned long long nSize);   // 0x0000000140B43680
// iblis: differs the registry global is typed as the registry here, as in the free path's units
void sub_0000000140B437E0(Registry_1405DB530* pRegistry, void* pEntry);   // 0x0000000140B437E0

extern Registry_1405DB530* g_0000000141C1C410;   // 0x0000000141C1C410
extern char g_0000000141C1C418[];   // 0x0000000141C1C418

// Bit 0 set: the slot holds a heap pointer (1 alone is empty); clear: the object lives in the slot itself.
struct Element_14152C700
{
    void* pData;                            // 0x000
    unsigned long long nSlot;               // 0x008
    char aPadding[0x110 - 0x10];
};

void sub_00000001407E1F40(Element_14152C700* pFirst, Element_14152C700* pLast);   // 0x00000001407E1F40
// iblis: differs the array here steps by 0x110 bytes per element, larger than the tree's Element_00000001407E1F40, so the range is typed with a 0x110-byte element
unsigned long long* sub_00000001407E2490(unsigned long long* pTo, const unsigned long long* pFrom);   // 0x00000001407E2490

extern Element_14152C700* g_0000000141D5CBE8;   // 0x0000000141D5CBE8
extern unsigned long long g_0000000141D5CBF0;   // 0x0000000141D5CBF0
extern unsigned long long g_0000000141D5CBF8;   // 0x0000000141D5CBF8

// Grows the global array of 0x110-byte elements to hold at least nMinimum: half again as many, or nMinimum when
// that is more. The elements move into a block from the shared registry; the old block goes back unless borrowed.
// 0x00000001407E0CE0
void sub_00000001407E0CE0(void* pUnused, unsigned long long nMinimum)
{
    const unsigned long long kMask = 0x7FFFFFFFFFFFFFFFull;
    unsigned long long nCapacity = g_0000000141D5CBF8 & kMask;
    if (nMinimum <= nCapacity)
        return;
    unsigned long long nNew = ((g_0000000141D5CBF8 >> 1) & 0x3FFFFFFFFFFFFFFFull) + nCapacity;
    if (nNew < nMinimum)
        nNew = nMinimum;
    g_0000000141D5CBF8 ^= (nNew ^ g_0000000141D5CBF8) & kMask;

    AcquireSRWLockExclusive((_RTL_SRWLOCK*)g_0000000141C1C418);
    Element_14152C700* pNew = (Element_14152C700*)sub_0000000140B43680(g_0000000141C1C410, 8, nNew * sizeof(Element_14152C700));
    ReleaseSRWLockExclusive((_RTL_SRWLOCK*)g_0000000141C1C418);

    Element_14152C700* pTo = pNew;
    Element_14152C700* pLast = g_0000000141D5CBE8 + g_0000000141D5CBF0;
    for (Element_14152C700* p = g_0000000141D5CBE8; p != pLast; ++p, ++pTo)
    {
        pTo->pData = p->pData;
        p->pData = nullptr;
        pTo->nSlot = 1;
        sub_00000001407E2490(&pTo->nSlot, &p->nSlot);
    }
    sub_00000001407E1F40(g_0000000141D5CBE8, g_0000000141D5CBE8 + g_0000000141D5CBF0);
    if (!(g_0000000141D5CBF8 & 0x8000000000000000ull))
    {
        void* pMemory = g_0000000141D5CBE8;
        AcquireSRWLockExclusive((_RTL_SRWLOCK*)g_0000000141C1C418);
        sub_0000000140B437E0(g_0000000141C1C410, pMemory);
        ReleaseSRWLockExclusive((_RTL_SRWLOCK*)g_0000000141C1C418);
    }
    g_0000000141D5CBE8 = pNew;
    g_0000000141D5CBF8 &= kMask;
}
