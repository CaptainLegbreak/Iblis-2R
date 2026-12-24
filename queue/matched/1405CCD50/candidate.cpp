// 0x00000001405CCD50  moves a range of 0xC0-byte entries into raw storage: copies the flag byte and the 0xA0-byte
// body and takes over the owned pointer at +0xB0 (the source's is cleared); returns the end of the destination.

#include <new>

struct Body_1405CCD50
{
    float afValues[40]; // 0x00
};

struct Entry_1405CCD50
{
    unsigned char nKind; // 0x00
    char aPad01[0x0F];
    Body_1405CCD50 tBody; // 0x10
    void* pOwned;         // 0xB0
    char aPadB8[0x08];

    Entry_1405CCD50(Entry_1405CCD50&& tOther)
        : nKind(tOther.nKind), tBody(tOther.tBody), pOwned(tOther.pOwned)
    {
        tOther.pOwned = nullptr;
    }
};

struct Backout_1405CCD50
{
    Entry_1405CCD50* pFirst;
    Entry_1405CCD50* pLast;

    void EmplaceBack(Entry_1405CCD50&& tEntry)
    {
        new (pLast) Entry_1405CCD50(static_cast<Entry_1405CCD50&&>(tEntry));
        ++pLast;
    }
    Entry_1405CCD50* Release()
    {
        pFirst = pLast;
        return pLast;
    }
};

// 0x00000001405CCD50
Entry_1405CCD50* sub_00000001405CCD50(void* pAllocator, Entry_1405CCD50* pFirst, Entry_1405CCD50* pLast, Entry_1405CCD50* pDest)
{ Entry_1405CCD50* l_pFirst = pFirst;
    Backout_1405CCD50 tBackout = {pDest, pDest};
    for (; l_pFirst != pLast; ++l_pFirst)
        tBackout.EmplaceBack(static_cast<Entry_1405CCD50&&>(*l_pFirst));
    return tBackout.Release();
}
