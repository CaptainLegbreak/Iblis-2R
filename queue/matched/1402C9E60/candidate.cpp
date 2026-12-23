extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
#include <new>
// Inserts a room into a list kept sorted by kind, then within a kind by one of the room's coordinates (the kind
// picks which one and in which direction); the node comes from the DRLG pool.
struct D2AllocatorStrc
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlignment);
};

void sub_00000001407D0100();   // 0x00000001407D0100
// iblis: differs this unit declares it on its own view of the same types
struct IAllocator_415AEB00;
extern IAllocator_415AEB00 allocator;   // 0x0000000141D0B100

struct Room_1402C9E60
{
    char pad00[0x24];
    int aCoords[2];                         // 0x24
};

struct Node_1402C9E60
{
    Room_1402C9E60* pRoom;                  // 0x00
    int nKind;                              // 0x08
    int nParam;                             // 0x0C
    void* p10 = nullptr;                    // 0x10
    int* pCoords;                           // 0x18
    Node_1402C9E60* pNext = nullptr;        // 0x20

    Node_1402C9E60(Room_1402C9E60* pR, int nK, int nP)
    {
        // non-original: compiler barrier, keeps the original order of the statements around it
        _ReadWriteBarrier();
        nKind = nK;
        nParam = nP;
        pRoom = pR;
        pCoords = pR->aCoords;
    }
};

__forceinline bool Before_1402C9E60(const Node_1402C9E60* pOther, int nKind, const int* pCoords)
{
    if (pOther->nKind > nKind)
        return true;
    if (pOther->nKind != nKind)
        return false;
    switch (nKind)
    {
    case 0:
        return pOther->pCoords[1] > pCoords[1];
    case 1:
        return pOther->pCoords[0] < pCoords[0];
    case 2:
        return pOther->pCoords[1] < pCoords[1];
    case 3:
        return pOther->pCoords[0] > pCoords[0];
    }
    return false;
}

// 0x00000001402C9E60
void sub_00000001402C9E60(Node_1402C9E60** ppHead, Room_1402C9E60* pRoom, int nKind, int nParam)
{
    sub_00000001407D0100();
    Node_1402C9E60* pNode = new (((D2AllocatorStrc*)((char*)&allocator))->Alloc(0x28, 0x10)) Node_1402C9E60(pRoom, nKind, nParam);

    Node_1402C9E60* pPrev = *ppHead;
    if (!pPrev)
    {
        *ppHead = pNode;
        return;
    }
    Node_1402C9E60* pCur = pPrev->pNext;
    if (!pCur)
    {
        if (pPrev->nKind > nKind)
            goto Front;
        if (pPrev->nKind == nKind)
        {
            switch (nKind)
            {
            case 0:
                if (pPrev->pCoords[1] > pNode->pCoords[1])
                    goto Front;
                break;
            case 1:
                if (pPrev->pCoords[0] < pNode->pCoords[0])
                {
                    pNode->pNext = pPrev;
                    *ppHead = pNode;
                    return;
                }
                break;
            case 2:
                if (pPrev->pCoords[1] < pNode->pCoords[1])
                {
                    pNode->pNext = pPrev;
                    *ppHead = pNode;
                    return;
                }
                break;
            case 3:
                if (pPrev->pCoords[0] > pNode->pCoords[0])
                    goto Front;
                break;
            }
        }
        goto Append;
    Front:
        pNode->pNext = pPrev;
        *ppHead = pNode;
        return;
    }
    else
    {
        for (; pCur; pPrev = pCur, pCur = pCur->pNext)
        {
            if (pCur->nKind > nKind)
                break;
            if (pCur->nKind == nKind)
            {
                switch (nKind)
                {
                case 0:
                    if (pCur->pCoords[1] > pNode->pCoords[1])
                        goto Append;
                    break;
                case 1:
                    if (pCur->pCoords[0] < pNode->pCoords[0])
                        goto Append;
                    break;
                case 2:
                    if (pCur->pCoords[1] < pNode->pCoords[1])
                        goto Append;
                    break;
                case 3:
                    if (pCur->pCoords[0] > pNode->pCoords[0])
                        goto Append;
                    break;
                }
            }
        }
    }
Append:
    pNode->pNext = pCur;
    pPrev->pNext = pNode;
}
