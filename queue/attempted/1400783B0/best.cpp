// 0x00000001400783B0  register a callback (captured pointer) in a free slot of the global table and point the
// handle at it (or at the end of the handle's forwarding chain)
#include <intrin.h>
using U64 = unsigned long long;
union Tagged14005F1C0 { unsigned char bHeap : 1; U64 nValue; };
void sub_000000014005EF70(Tagged14005F1C0*);   // 0x000000014005EF70
struct Target_1400783B0 { virtual void Destroy(int); };
extern void* g_000000014162C000[];   // 0x000000014162C000

struct Callback_1400783B0
{
    U64 nWord;
    U64 nStorage0;
    U64 nStorage1;
    U64 nStorage2;
    U64 nStorage3;
    void Reset()
    {
        Target_1400783B0* pTarget = (*reinterpret_cast<const unsigned char*>(this) & 1) ? reinterpret_cast<Target_1400783B0*>(nWord & ~1ull) : reinterpret_cast<Target_1400783B0*>(this);
        if (pTarget)
        {
            pTarget->Destroy(0);
            sub_000000014005EF70(reinterpret_cast<Tagged14005F1C0*>(this));
        }
    }
    ~Callback_1400783B0() { Reset(); }
};

struct Head_14151F380
{
    char pad00[0x20];
    U64 nFree;                          // 0x20
};
struct Node_1400783B0
{
    void* pNext;                        // 0x00
    int nKey;                           // 0x08
    Callback_1400783B0 tCallback;       // 0x10
};
struct Insert_1400783B0
{
    Node_1400783B0* pNode;
    void* pBucket;
    bool bInserted;
    void* pExtra;
};
struct Entry_140078AF0
{
    unsigned char pad00[0x28];
    int nTarget;    // 0x28
};

Head_14151F380* sub_000000014007A390();   // 0x000000014007A390
Insert_1400783B0* sub_000000014007BD30(Head_14151F380* pHead, Insert_1400783B0* pResult, U64 nSlot, int* pId);   // 0x000000014007BD30
void sub_000000014007BF60(Callback_1400783B0* pTo, Callback_1400783B0* pFrom);   // 0x000000014007BF60
Entry_140078AF0* sub_000000014007A5A0(int nId);   // 0x000000014007A5A0
// iblis: differs the entry's forward id is read here
void sub_000000014007A460(int nId);   // 0x000000014007A460

struct Handle_1400783B0
{
    int nId;
};

// 0x00000001400783B0
Handle_1400783B0* sub_00000001400783B0(Handle_1400783B0* pHandle, void* pCapture)
{
    Handle_1400783B0 tNew;
    {
        Callback_1400783B0 tCallback;
        tCallback.nWord = reinterpret_cast<U64>(g_000000014162C000);
        tCallback.nStorage0 = reinterpret_cast<U64>(pCapture);
        Head_14151F380* pHead = sub_000000014007A390();
        U64 nFree = pHead->nFree;
        unsigned long nSlot;
        _BitScanForward64(&nSlot, nFree);
        nFree &= ~(1ull << nSlot);
        pHead->nFree = nFree;
        int nId = nSlot + 1;
        Insert_1400783B0 tResult;
        sub_000000014007BD30(pHead, &tResult, nSlot, &nId);
        Node_1400783B0* pNode = tResult.pNode;
        sub_000000014007BF60(&pNode->tCallback, &tCallback);
        tNew.nId = pNode->nKey;
    }
    if (!pHandle->nId)
    {
        int nOld = pHandle->nId;
        pHandle->nId = 0;
        sub_000000014007A460(nOld);
        pHandle->nId = tNew.nId;
    }
    else
    {
        Entry_140078AF0* pEntry = sub_000000014007A5A0(pHandle->nId);
        while (pEntry->nTarget)
            pEntry = sub_000000014007A5A0(pEntry->nTarget);
        pEntry->nTarget = tNew.nId;
    }
    tNew.nId = 0;
    sub_000000014007A460(tNew.nId);
    return pHandle;
}
