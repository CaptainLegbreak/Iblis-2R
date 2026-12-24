#include <intrin.h>

struct RefCount_1401742E0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    volatile long nUses;    // 0x08
    volatile long nWeaks;   // 0x0C
};

struct Typed_1407DC660
{
    unsigned int nTypeTag;   // 0x00
};

struct Node_1407DC660
{
    int nKind;                       // 0x00
    unsigned char pad04[4];
    Typed_1407DC660* pPayload;       // 0x08
};

struct SharedPtr_1407DC660
{
    Node_1407DC660* pObject;         // 0x00
    RefCount_1401742E0* pRep;        // 0x08

    ~SharedPtr_1407DC660()
    {
        RefCount_1401742E0* pCount = pRep;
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
// 0x00000001407DC660
Typed_1407DC660* sub_00000001407DC660(SharedPtr_1407DC660 tNode)
{
    if (tNode.pObject->nKind != 3)
        return nullptr;
    Typed_1407DC660* pPayload = tNode.pObject->pPayload;
    if (pPayload && pPayload->nTypeTag != 0x2845443C)
        pPayload = nullptr;
    return pPayload;
}
