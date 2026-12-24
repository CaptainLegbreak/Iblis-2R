struct Vector3_1408DBFE0
{
    float x, y, z;
};

struct ByteBuffer_14077C720;
bool sub_000000014077D890(ByteBuffer_14077C720* pBuffer, unsigned int nCapacity);   // 0x000000014077D890

// A growable buffer of bytes.
struct Scratch_1408DBFE0
{
    unsigned char* pData;                   // 0x00
    unsigned int nSize;                     // 0x08
    unsigned int nCapacity;                 // 0x0C

    __forceinline bool SetCapacity(unsigned int nCount)
    {
        if (!sub_000000014077D890((ByteBuffer_14077C720*)this, nCount))
            return false;
        return true;
    }
    __forceinline bool Reserve(unsigned int nCount)
    {
        if (nCount <= nCapacity)
            return true;
        unsigned int nGrow;
        if (!nCount)
            nGrow = nCount + 8;
        else
        {
            nGrow = nCount + 8 + (nCount >> 1);
            if (nGrow < nCount)
                return false;
        }
        return SetCapacity(nGrow);
    }
    __forceinline bool Resize(unsigned int nCount)
    {
        if (nCount > nSize)
        {
            if (!nCapacity)
            {
                if (!SetCapacity(nCount))
                    return false;
            }
            else if (!Reserve(nCount))
                return false;
        }
        nSize = nCount;
        return true;
    }
};

struct Delegate_1408DCC70
{
    void* pObject;                          // 0x00
    void (*pfnCall)(void*);                 // 0x08
};
struct Array_1408DCC70;
Array_1408DCC70* sub_00000001408DCC70(Array_1408DCC70* pArray, const Delegate_1408DCC70* pDelegate);   // 0x00000001408DCC70

// The verified callee, kept in this unit so the compiler knows which registers it leaves alone, as LTCG did.
struct Slot_1408B8C60
{
    void* pItem;
    int nCount;
    char padC[4];

    bool IsSet() const { return pItem && nCount != 0; }
};

struct Slots_1408B8C60
{
    Slot_1408B8C60 aSlots[7];

    bool AnySet() const
    {
        return aSlots[0].IsSet() || aSlots[1].IsSet() || aSlots[2].IsSet() || aSlots[3].IsSet() || aSlots[4].IsSet() ||
               aSlots[5].IsSet() || aSlots[6].IsSet();
    }
};

// True when no slot is set, or when the set slots from the third on disagree with the first slot's count (the
// second slot's count when the first is not set).
// 0x00000001408B8C60
static __declspec(noinline) bool sub_00000001408B8C60(const Slots_1408B8C60* pThis)
{
    if (!pThis->AnySet())
        return true;
    int nCount = pThis->aSlots[0].IsSet() ? pThis->aSlots[0].nCount : pThis->aSlots[1].nCount;
    if (pThis->aSlots[2].IsSet() && pThis->aSlots[2].nCount != nCount)
        return true;
    if (pThis->aSlots[3].IsSet() && pThis->aSlots[3].nCount != nCount)
        return true;
    if (pThis->aSlots[4].IsSet() && pThis->aSlots[4].nCount != nCount)
        return true;
    if (pThis->aSlots[5].IsSet() && pThis->aSlots[5].nCount != nCount)
        return true;
    if (pThis->aSlots[6].IsSet() && pThis->aSlots[6].nCount != nCount)
        return true;
    return false;
}

bool sub_00000001408B8D30(const void* pThis);   // 0x00000001408B8D30
struct Object_1408DCBF0;
void sub_00000001408DCBF0(Object_1408DCBF0* pThis, void* pContext);   // 0x00000001408DCBF0
void sub_0000000140E58A90(void* pObject);   // 0x0000000140E58A90
void sub_0000000140E59580(void* pObject);   // 0x0000000140E59580
void sub_0000000140E57B60(void* pList, void* pContext);   // 0x0000000140E57B60

struct ListenerList_140E596D0;
struct Listener_140E596D0
{
    bool bActive;                           // 0x00
    char pad01[3];
    Vector3_1408DBFE0 vPosition;            // 0x04

    void Setup(const Vector3_1408DBFE0& vNew, bool bNew)
    {
        vPosition = vNew;
        bActive = bNew;
    }
    bool Register(ListenerList_140E596D0* pList, void* pContextIn, int nContextIn);   // 0x0000000140E596D0
};

struct Stream_1408DBFE0
{
    unsigned int nFlags;                    // 0x00
    unsigned int n04;
};
struct Item_1408DBFE0
{
    unsigned int nStream;                   // 0x000
    char pad004[4];
    Listener_140E596D0 tListener;           // 0x008
    void* pData;                            // 0x018
    unsigned int nCount;                    // 0x020
    char pad024[0x154];
};
struct Source_1408DBFE0
{
    char pad00[0x38];
    Vector3_1408DBFE0 vPosition;            // 0x38
    char pad44[0xC];
};
struct Block_1408DBFE0
{
    void* pData;                            // 0x00
    unsigned int nCount;                    // 0x08
};

struct Task_1408DBFE0
{
    char pad000[0x388];
    unsigned char n1E8;                     // 0x388
    char pad389[0x17];
    const Stream_1408DBFE0* pStreams;       // 0x3A0
    unsigned int nStreams;                  // 0x3A8
    char pad3AC[0x26];
    bool bCallbacks;                        // 0x3D2
    char pad3D3[0x99];
    unsigned char nFlags;                   // 0x46C
    char pad46D[0x6B];
    bool bSorted;                           // 0x4D8
    char pad4D9[0x17F];
    char aListeners[0x59];                  // 0x658
    unsigned char bAny;                     // 0x6B1
    char pad6B2[2];
    unsigned int nElements;                 // 0x6B4
    char pad6B8[0x2D0];
    Item_1408DBFE0* pItems;                 // 0x988
    unsigned int nItems;                    // 0x990
    char pad994[4];
    Listener_140E596D0 tExtra;              // 0x998
    void* pExtraData;                       // 0x9A8
    unsigned int nExtraCount;               // 0x9B0
    char pad9B4[0x154];
    char aSlots[0x70];                      // 0xB08
    char aMore[0x18];                       // 0xB78
    Block_1408DBFE0 tBlock;                 // 0xB90
    char padBA0[8];
    Scratch_1408DBFE0 tScratch;             // 0xBA8

    bool Start(void* pUnused, Source_1408DBFE0* const* ppSources, void* pContext);
};

// Prepares the task's items for the active streams, registers their listeners and callbacks, and starts the list.
// 0x00000001408DBFE0
bool Task_1408DBFE0::Start(void* pUnused, Source_1408DBFE0* const* ppSources, void* pContext)
{
    if (nStreams > 0)
    {
        unsigned int nBytes = 0;
        const bool bAnyItem = bSorted && (nFlags & 2) != 0;
        const bool bActive = bAnyItem || (nFlags & 1) != 0;
        for (unsigned int i = 0; i < nItems; ++i)
        {
            Item_1408DBFE0& tItem = pItems[i];
            if ((pStreams[tItem.nStream].nFlags & 1) != 0 && tItem.pData && tItem.nCount)
            {
                tItem.tListener.Setup((*ppSources)[i].vPosition, bActive);
                bAny |= (unsigned char)bAnyItem;
                nBytes += tItem.tListener.bActive ? ((nElements + 1) & ~1u) * 16 : 0;
            }
        }
        if (!tScratch.Resize(nBytes))
            return false;
        unsigned char* pScratch = tScratch.pData;
        for (unsigned int i = 0; i < nItems; ++i)
        {
            Item_1408DBFE0& tItem = pItems[i];
            if ((pStreams[tItem.nStream].nFlags & 1) != 0 && tItem.pData && tItem.nCount)
            {
                const unsigned int nSize = tItem.tListener.bActive ? ((nElements + 1) & ~1u) * 16 : 0;
                void* pBlock = nSize ? pScratch : nullptr;
                pScratch += nSize;
                if (!tItem.tListener.Register((ListenerList_140E596D0*)aListeners, pBlock, nBytes))
                    return false;
            }
        }
    }
    if (bCallbacks)
    {
        if (!sub_00000001408B8C60((const Slots_1408B8C60*)aSlots))
        {
            Delegate_1408DCC70 tDelegate;
            tDelegate.pfnCall = sub_0000000140E58A90;
            tDelegate.pObject = aSlots;
            sub_00000001408DCC70((Array_1408DCC70*)aListeners, &tDelegate);
        }
        if (!sub_00000001408B8D30(aMore))
        {
            Delegate_1408DCC70 tDelegate;
            tDelegate.pfnCall = sub_0000000140E59580;
            tDelegate.pObject = aMore;
            sub_00000001408DCC70((Array_1408DCC70*)aListeners, &tDelegate);
        }
        Block_1408DBFE0* pBlock = &tBlock;
        if (pBlock->pData && pBlock->nCount)
            sub_00000001408DCBF0((Object_1408DCBF0*)aListeners, pBlock);
        if ((n1E8 & 1) != 0 && pExtraData && nExtraCount)
        {
            if (!tExtra.Register((ListenerList_140E596D0*)aListeners, nullptr, 0))
                return false;
        }
    }
    sub_0000000140E57B60(aListeners, pContext);
    return true;
}
