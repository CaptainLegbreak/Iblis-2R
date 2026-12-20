#include <intrin.h>

struct RefCount_1401B1C30
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    volatile long nUses;    // 0x08
    volatile long nWeaks;   // 0x0C
};

struct Typed_14084D7A0
{
    unsigned int nTypeTag;   // 0x00
};

struct Node_14084D7A0
{
    int nKind;                       // 0x00
    unsigned char pad04[4];
    Typed_14084D7A0* pPayload;       // 0x08
};

struct SharedPtr_14084D7A0
{
    Node_14084D7A0* pObject;         // 0x00
    RefCount_1401B1C30* pRep;        // 0x08

    ~SharedPtr_14084D7A0()
    {
        RefCount_1401B1C30* pCount = pRep;
        if (pCount)
        {
            if (_InterlockedExchangeAdd(&pCount->nUses, -1) == 1)
            {
                pCount->Destroy();
                long nWeaks = _InterlockedExchangeAdd(&pCount->nWeaks, -1);
                if (nWeaks - 1 == 0)
                    pCount->DeleteThis();
            }
        }
    }
};

// Returns the node's payload when the node is of kind 3 and the payload carries type tag 0x2845443C, else null;
// takes the shared pointer by value and drops it.
// 0x000000014084D7A0
Typed_14084D7A0* sub_000000014084D7A0(SharedPtr_14084D7A0 tNode)
{
    if (tNode.pObject->nKind != 3)
        return nullptr;
    Typed_14084D7A0* pPayload = tNode.pObject->pPayload;
    if (pPayload && pPayload->nTypeTag != 0x2845443C)
        pPayload = nullptr;
    return pPayload;
}
