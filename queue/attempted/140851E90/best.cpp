struct _RTL_SRWLOCK
{
    void* Ptr;
};

extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

struct Registry_14064ACE0;

void* sub_0000000140BBD990(Registry_14064ACE0* pRegistry, unsigned long long nAlign, unsigned long long nSize);   // 0x0000000140BBD990
// iblis: differs the registry global is typed as the registry here, as in the free path's units
void sub_0000000140BBDAF0(Registry_14064ACE0* pRegistry, void* pEntry);   // 0x0000000140BBDAF0

extern Registry_14064ACE0* g_0000000141D0B5E0;   // 0x0000000141D0B5E0
extern char g_0000000141D0B5E8[];   // 0x0000000141D0B5E8

// Bit 0 set: the slot holds a heap pointer (1 alone is empty); clear: the object lives in the slot itself.
struct Element_1415BAEA0
{
    void* pData;                            // 0x000
    unsigned long long nSlot;               // 0x008
    char aPadding[0x110 - 0x10];
};

void sub_00000001408530F0(Element_1415BAEA0* pFirst, Element_1415BAEA0* pLast);   // 0x00000001408530F0
// iblis: differs the array here steps by 0x110 bytes per element, larger than the tree's Element_00000001408530F0, so the range is typed with a 0x110-byte element
unsigned long long* sub_0000000140853640(unsigned long long* pTo, const unsigned long long* pFrom);   // 0x0000000140853640

extern Element_1415BAEA0* g_0000000141E4BE98;   // 0x0000000141E4BE98
extern unsigned long long g_0000000141E4BEA0;   // 0x0000000141E4BEA0
extern unsigned long long g_0000000141E4BEA8;   // 0x0000000141E4BEA8

// Grows the global array of 0x110-byte elements to hold at least nMinimum: half again as many, or nMinimum when
// that is more. The elements move into a block from the shared registry; the old block goes back unless borrowed.
// 0x0000000140851E90
void sub_0000000140851E90(void* pUnused, unsigned long long nMinimum)
{
    const unsigned long long kMask = 0x7FFFFFFFFFFFFFFFull;
    unsigned long long nCapacity = g_0000000141E4BEA8 & kMask;
    if (nMinimum <= nCapacity)
        return;
    unsigned long long nNew = ((g_0000000141E4BEA8 >> 1) & 0x3FFFFFFFFFFFFFFFull) + nCapacity;
    if (nNew < nMinimum)
        nNew = nMinimum;
    g_0000000141E4BEA8 ^= (nNew ^ g_0000000141E4BEA8) & kMask;

    AcquireSRWLockExclusive((_RTL_SRWLOCK*)g_0000000141D0B5E8);
    Element_1415BAEA0* pNew = (Element_1415BAEA0*)sub_0000000140BBD990(g_0000000141D0B5E0, 8, nNew * sizeof(Element_1415BAEA0));
    ReleaseSRWLockExclusive((_RTL_SRWLOCK*)g_0000000141D0B5E8);

    Element_1415BAEA0* pTo = pNew;
    Element_1415BAEA0* pLast = g_0000000141E4BE98 + g_0000000141E4BEA0;
    for (Element_1415BAEA0* p = g_0000000141E4BE98; p != pLast; ++p, ++pTo)
    {
        pTo->pData = p->pData;
        p->pData = nullptr;
        pTo->nSlot = 1;
        sub_0000000140853640(&pTo->nSlot, &p->nSlot);
    }
    sub_00000001408530F0(g_0000000141E4BE98, g_0000000141E4BE98 + g_0000000141E4BEA0);
    if (!(g_0000000141E4BEA8 & 0x8000000000000000ull))
    {
        void* pMemory = g_0000000141E4BE98;
        AcquireSRWLockExclusive((_RTL_SRWLOCK*)g_0000000141D0B5E8);
        sub_0000000140BBDAF0(g_0000000141D0B5E0, pMemory);
        ReleaseSRWLockExclusive((_RTL_SRWLOCK*)g_0000000141D0B5E8);
    }
    g_0000000141E4BE98 = pNew;
    g_0000000141E4BEA8 &= kMask;
}
