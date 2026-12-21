// 0x000000014063C6C0  moves a range of 0xC0-byte entries into raw storage: copies the flag byte and the 0xA0-byte
// body and takes over the owned pointer at +0xB0 (the source's is cleared); returns the end of the destination.

#include <new>

struct Body_14063C6C0
{
    float afValues[40];                 // 0x00
};

struct Entry_14063C6C0
{
    unsigned char nKind;                // 0x00
    char aPad01[0x0F];
    Body_14063C6C0 tBody;               // 0x10
    void* pOwned;                       // 0xB0
    char aPadB8[0x08];

    Entry_14063C6C0(Entry_14063C6C0&& tOther)
        : nKind(tOther.nKind), tBody(tOther.tBody), pOwned(tOther.pOwned)
    {
        tOther.pOwned = nullptr;
    }
};

struct Backout_14063C6C0
{
    Entry_14063C6C0* pFirst;
    Entry_14063C6C0* pLast;

    void EmplaceBack(Entry_14063C6C0&& tEntry)
    {
        new (pLast) Entry_14063C6C0(static_cast<Entry_14063C6C0&&>(tEntry));
        ++pLast;
    }
    Entry_14063C6C0* Release()
    {
        pFirst = pLast;
        return pLast;
    }
};

// 0x000000014063C6C0
Entry_14063C6C0* sub_000000014063C6C0(void* pAllocator, Entry_14063C6C0* pFirst, Entry_14063C6C0* pLast, Entry_14063C6C0* pDest)
{
    Backout_14063C6C0 tBackout = { pDest, pDest };
    for (; pFirst != pLast; ++pFirst)
        tBackout.EmplaceBack(static_cast<Entry_14063C6C0&&>(*pFirst));
    return tBackout.Release();
}
