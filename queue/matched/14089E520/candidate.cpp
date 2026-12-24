// 0x000000014089E520  assigns six 0x10-byte handles from a source array; if any source handle is empty,
// releases the shared reference held at +0x140.

#include <intrin.h>

#pragma intrinsic(_InterlockedExchangeAdd, _InterlockedDecrement)

struct RefCount_14089E520
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    long volatile nUses;    // 0x08
    long volatile nWeaks;   // 0x0C
};

struct Handle_14089E520
{
    void* pObject;      // 0x00
    void* pControl;     // 0x08
    Handle_14089E520& operator=(const Handle_14089E520& tOther);   // 0x0000000140170660
};

struct HandleArray_14089E520
{
    Handle_14089E520 aElems[6];
};

struct Owner_14089E520
{
    char pad0x00[0xE0];
    HandleArray_14089E520 tHandles;     // 0xE0
    void* pShared;                      // 0x140
    RefCount_14089E520* pSharedRep;     // 0x148
};


inline const Handle_14089E520* FindEmpty_14089E520(const Handle_14089E520* pFirst, const Handle_14089E520* pLast)
{
    for (; pFirst != pLast; ++pFirst)
        if (pFirst->pObject == nullptr)
            break;
    return pFirst;
}

// 0x000000014089E520
void sub_000000014089E520(Owner_14089E520* pOwner, const HandleArray_14089E520* pHandles)
{
    pOwner->tHandles = *pHandles;
    if (FindEmpty_14089E520(pHandles->aElems, pHandles->aElems + 6) != pHandles->aElems + 6)
    {
        {
            RefCount_14089E520* pRep = pOwner->pSharedRep;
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
