// 0x000000014090FB40  assigns six 0x10-byte handles from a source array; if any source handle is empty,
// releases the shared reference held at +0x140.

extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
extern "C" long _InterlockedDecrement(long volatile* pAddend);
#pragma intrinsic(_InterlockedExchangeAdd, _InterlockedDecrement)

struct RefCount_14090FB40
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    long volatile nUses;    // 0x08
    long volatile nWeaks;   // 0x0C
};

struct Handle_14090FB40
{
    void* pObject;      // 0x00
    void* pControl;     // 0x08
    Handle_14090FB40& operator=(const Handle_14090FB40& tOther);   // 0x00000001401ADFB0
};

struct HandleArray_14090FB40
{
    Handle_14090FB40 aElems[6];
};

struct Owner_14090FB40
{
    char pad0x00[0xE0];
    HandleArray_14090FB40 tHandles;     // 0xE0
    void* pShared;                      // 0x140
    RefCount_14090FB40* pSharedRep;     // 0x148
};


inline const Handle_14090FB40* FindEmpty_14090FB40(const Handle_14090FB40* pFirst, const Handle_14090FB40* pLast)
{
    for (; pFirst != pLast; ++pFirst)
        if (pFirst->pObject == nullptr)
            break;
    return pFirst;
}

// 0x000000014090FB40
void sub_000000014090FB40(Owner_14090FB40* pOwner, const HandleArray_14090FB40* pHandles)
{
    pOwner->tHandles = *pHandles;
    if (FindEmpty_14090FB40(pHandles->aElems, pHandles->aElems + 6) != pHandles->aElems + 6)
    {
        {
            RefCount_14090FB40* pRep = pOwner->pSharedRep;
            pOwner->pShared = nullptr;
            pOwner->pSharedRep = nullptr;
            if (pRep != nullptr)
            {
                if (_InterlockedExchangeAdd(&pRep->nUses, -1) == 1)
                {
                    pRep->Destroy();
                    long nWeaks = _InterlockedExchangeAdd(&pRep->nWeaks, -1);
                    if (nWeaks - 1 == 0)
                        pRep->DeleteThis();
                }
            }
        }
    }
}
