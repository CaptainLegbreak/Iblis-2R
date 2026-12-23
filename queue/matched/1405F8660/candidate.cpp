// Takes a texture atlas from its pool and divides its 2048 by 2048 pages into slots of one size, each with a border of
// one pixel.
#include <new>

struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern _RTL_SRWLOCK g_0000000141E26BB8;   // 0x0000000141E26BB8
struct sub_0000000140BC7BB0_Object;
extern sub_0000000140BC7BB0_Object g_0000000141E26B20;   // 0x0000000141E26B20
void* sub_0000000140BC8000(sub_0000000140BC7BB0_Object*);   // 0x0000000140BC8000
// Texture sizes must be powers of two.
extern bool g_0000000141D0B6C9;   // 0x0000000141D0B6C9

struct Link_1405F8660
{
    Link_1405F8660* pNext;   // 0x00
    Link_1405F8660* pPrev;   // 0x08
};

struct LinkZ_1405F8660 : Link_1405F8660
{
    LinkZ_1405F8660() { pPrev = nullptr; pNext = nullptr; }
};

struct List_1405F8660
{
    Link_1405F8660 tHead;   // 0x00

    List_1405F8660() { tHead.pPrev = &tHead; tHead.pNext = &tHead; }
    void PushBack(Link_1405F8660* pLink)
    {
        pLink->pPrev = tHead.pPrev;
        pLink->pNext = &tHead;
        tHead.pPrev = pLink;
        pLink->pPrev->pNext = pLink;
    }
};

struct Atlas_1405F8660;
struct Slot_1405F8660
{
    Atlas_1405F8660* pAtlas;   // 0x00
    int nFormat;   // 0x08
    unsigned short nId;   // 0x0C
    int nPage;   // 0x10
    int nX;   // 0x14
    int nY;   // 0x18
    unsigned char b1C;   // 0x1C
    int n20;   // 0x20
    int n24;   // 0x24
    void* p28;   // 0x28
    void* p30;   // 0x30
    void* p38;   // 0x38
    int n40;   // 0x40
    LinkZ_1405F8660 tLink;   // 0x48
};

struct Vector_1405F8C70;
Slot_1405F8660* sub_00000001405F8C70(Vector_1405F8C70* pVector, Slot_1405F8660* pFirst, Slot_1405F8660* pLast);   // 0x00000001405F8C70
// iblis: differs the same record under the type this unit uses

struct Vector_1405F8E20
{
    Slot_1405F8660* pData;   // 0x00
    unsigned long long nSize;   // 0x08
    unsigned long long nCapacity : 63;   // 0x10
    unsigned long long bNotOwned : 1;

    Vector_1405F8E20() : pData(nullptr), nSize(0), nCapacity(0), bNotOwned(0) {}
    void Reserve(unsigned long long nRequired);   // 0x00000001405F8E20
    void Resize(unsigned long long nNew)
    {
        if (nNew < nSize)
        {
            // non-original: the array is new here, so the original folds its data pointer to null.
            Slot_1405F8660* const pNew = nullptr;
            sub_00000001405F8C70((Vector_1405F8C70*)this, pNew + nNew, pNew + nSize);
        }
        else if (nNew > nSize)
        {
            Reserve(nNew);
            Slot_1405F8660* pEnd = pData + nNew;
            for (Slot_1405F8660* p = pData + nSize; p != pEnd; ++p)
                new (p) Slot_1405F8660();
            nSize = nNew;
        }
    }
};

struct Array_1405F8660
{
    unsigned long long* pData;   // 0x00
    unsigned long long nSize;   // 0x08
    unsigned long long nCapacity;   // 0x10

    Array_1405F8660() : pData(nullptr), nSize(0), nCapacity(0) {}
};
void sub_00000001402A3C20(Array_1405F8660* self, unsigned long long next);   // 0x00000001402A3C20
// iblis: differs the same array under the type this unit uses

struct Size_1405F8660
{
    int nWidth;   // 0x00
    int nHeight;   // 0x04

    Size_1405F8660() = default;
    Size_1405F8660(const Size_1405F8660& t) = default;
    void operator=(const Size_1405F8660& t) { nWidth = t.nWidth; nHeight = t.nHeight; }
};

inline int RoundUp(int n)
{
    if (g_0000000141D0B6C9)
    {
        if (n < 0)
            return 0;
        int v = n - 1;
        v |= v >> 1;
        v |= v >> 2;
        v |= v >> 4;
        v |= v >> 8;
        return (v | (v >> 16)) + 1;
    }
    return n;
}

struct Atlas_1405F8660
{
    int nFormat;   // 0x00
    Vector_1405F8E20 tSlots;   // 0x08
    Array_1405F8660 tPages;   // 0x20
    List_1405F8660 tUsed;   // 0x38
    List_1405F8660 tFree;   // 0x48
    unsigned int nPageWidth;   // 0x58
    unsigned int nPageHeight;   // 0x5C
    Size_1405F8660 tSize;   // 0x60
    unsigned int nSlotWidth;   // 0x68
    unsigned int nSlotHeight;   // 0x6C
};

inline Atlas_1405F8660* AllocateAtlas()
{
    AcquireSRWLockExclusive(&g_0000000141E26BB8);
    void* pMemory = sub_0000000140BC8000(&g_0000000141E26B20);
    ReleaseSRWLockExclusive(&g_0000000141E26BB8);
    return new (pMemory) Atlas_1405F8660();
}

// 0x00000001405F8660
Atlas_1405F8660* sub_00000001405F8660(int nFormat, Size_1405F8660 tSize, unsigned int nPages)
{
    Atlas_1405F8660* pAtlas = AllocateAtlas();
    pAtlas->nFormat = nFormat;
    pAtlas->tSize = tSize;
    pAtlas->nSlotWidth = RoundUp(tSize.nWidth + 2);
    pAtlas->nSlotHeight = RoundUp(tSize.nHeight + 2);
    pAtlas->nPageWidth = 0x800;
    pAtlas->nPageHeight = 0x800;
    unsigned int nX = 0;
    unsigned int nY = 0;
    int nPage = 0;
    nPages *= pAtlas->nPageHeight / pAtlas->nSlotHeight * (pAtlas->nPageWidth / pAtlas->nSlotWidth);
    const unsigned long long nSlots = nPages;
    pAtlas->tSlots.Resize(nSlots);

    for (unsigned long long i = 0; i < nSlots; ++i)
    {
        Slot_1405F8660& tSlot = pAtlas->tSlots.pData[i];
        tSlot.nId = (unsigned short)(i + 1);
        tSlot.nX = nX + 1;
        tSlot.nY = nY + 1;
        tSlot.pAtlas = pAtlas;
        tSlot.nFormat = nFormat;
        tSlot.nPage = nPage;
        tSlot.n40 = -1;
        nX += pAtlas->nSlotWidth;
        if (nX + pAtlas->nSlotWidth > 0x800)
        {
            nX = 0;
            nY += pAtlas->nSlotHeight;
            if (nY + pAtlas->nSlotHeight > 0x800)
            {
                nY = 0;
                ++nPage;
            }
        }
        pAtlas->tFree.PushBack(&tSlot.tLink);
    }
    sub_00000001402A3C20(&pAtlas->tPages, nPage);
    return pAtlas;
}
