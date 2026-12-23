extern "C" long _InterlockedExchangeAdd(long volatile* pTarget, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs the hook and this fallback are called with the same (pointer, 0) pair here; edx is zeroed for both

struct Counted_140F7C8B0
{
    virtual ~Counted_140F7C8B0();
    long volatile nRefs;
};

struct Owner_140F7C8B0
{
    char pad0[0x14];
    unsigned short wFlags;
    char pad16[0x12C - 0x16];
    bool bActive;
    char pad12D[0x200 - 0x12D];
    Counted_140F7C8B0* pItem;
};

// Drops the item held at +0x200, then clears flag 0x10 and the active byte.
// 0x0000000140F7C8B0
void sub_0000000140F7C8B0(Owner_140F7C8B0* pThis)
{
    Counted_140F7C8B0* pItem = pThis->pItem;
    if (pItem)
    {
        pThis->pItem = 0;
        if (_InterlockedExchangeAdd(&pItem->nRefs, -1) == 1)
        {
            pItem->~Counted_140F7C8B0();
            if (g_0000000141DE7278)
                g_0000000141DE7278(pItem, 0);
            else
                sub_00000001407E3030(pItem, 0);
        }
    }
    pThis->wFlags &= ~0x10;
    pThis->bActive = false;
}
