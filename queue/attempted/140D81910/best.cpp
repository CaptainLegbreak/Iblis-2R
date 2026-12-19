// Resolves a handle (generation in the low 16 bits, slot index in bits 16-27, owner index in the top 4 bits) to
// the object in its owner's slot table, writing it to the optional output; returns a result code.
struct Link_140D81910
{
    Link_140D81910* pNext;                  // 0x00
    Link_140D81910* pPrev;                  // 0x08
};

union Handle_140D81910
{
    unsigned int nValue;
    struct
    {
        unsigned int nGeneration : 16;
        unsigned int nSlot : 12;
        unsigned int nOwner : 4;
    };
};

struct Slot_140D81910
{
    char pad00[0x70];
    void* pObject;                          // 0x70
    char pad78[0x98];
    Handle_140D81910 tHandle;               // 0x110
    char pad114[0x18C];
};

struct Owner_140D81910
{
    void* pVtbl;                            // 0x00
    Link_140D81910 tLink;                   // 0x08
    char pad18[0x230];
    int nSlotCount;                         // 0x248
    char pad24C[0x4];
    Slot_140D81910* pSlots;                 // 0x250
    char pad258[0x934C];
    unsigned int nIndex;                    // 0x95A4
};

extern Owner_140D81910** g_0000000141998658;   // 0x0000000141998658

inline Owner_140D81910* OwnerOf_140D81910(Link_140D81910* pLink)
{
    return pLink ? (Owner_140D81910*)((char*)pLink - 8) : nullptr;
}

// 0x0000000140D81910
int sub_0000000140D81910(Handle_140D81910 tHandle, void** ppObject)
{
    unsigned int nGeneration = tHandle.nGeneration;
    int nSlot = tHandle.nSlot;
    unsigned int nOwner = tHandle.nOwner;
    int nResult = 0;
    Owner_140D81910* pOwner;
    Slot_140D81910* pSlots;
    Slot_140D81910* pEntry;
    if (!nGeneration)
        goto invalid;
    {
        Owner_140D81910* pHead = *g_0000000141998658;
        for (pOwner = OwnerOf_140D81910(pHead->tLink.pNext); pOwner != pHead; pOwner = OwnerOf_140D81910(pOwner->tLink.pNext))
        {
            if (pOwner->nIndex == nOwner)
                goto found;
        }
        goto invalid;
    }
found:
    pSlots = pOwner->pSlots;
    if (!pSlots)
    {
        nResult = 0x4F;
        goto done;
    }
    if (nSlot >= pOwner->nSlotCount)
        goto invalid;
    pEntry = &pSlots[nSlot];
    if (nGeneration != 0xFFFF && pEntry->tHandle.nValue != tHandle.nValue)
    {
        nResult = (unsigned int)(pEntry->tHandle.nGeneration - nGeneration) >= 2 ? 0xB : 0x24;
        goto done;
    }
    if (!ppObject)
        nResult = 0x25;
    else
        *ppObject = pEntry->pObject;
    return nResult;
invalid:
    nResult = 0x24;
done:
    if (ppObject)
        *ppObject = nullptr;
    return nResult;
}
