// 0x0000000140087170  register a callback (captured pointer) in a free slot of the global table and point the
// handle at it (or at the end of the handle's forwarding chain)
#include <intrin.h>
using U64 = unsigned long long;
union Tagged14005F1C0 { unsigned char bHeap : 1; U64 nValue; };
void sub_000000014005F1C0(Tagged14005F1C0*);   // 0x000000014005F1C0
struct Target_140087170 { virtual void Destroy(int); };
extern void* g_0000000141718808[];   // 0x0000000141718808

struct Callback_140087170
{
    U64 nWord;
    U64 nStorage0;
    U64 nStorage1;
    U64 nStorage2;
    U64 nStorage3;
    void Reset()
    {
        Target_140087170* pTarget = (*reinterpret_cast<const unsigned char*>(this) & 1) ? reinterpret_cast<Target_140087170*>(nWord & ~1ull) : reinterpret_cast<Target_140087170*>(this);
        if (pTarget)
        {
            pTarget->Destroy(0);
            sub_000000014005F1C0(reinterpret_cast<Tagged14005F1C0*>(this));
        }
    }
    ~Callback_140087170() { Reset(); }
};

struct Head_1415ADA70
{
    char pad00[0x20];
    U64 nFree;                          // 0x20
};
struct Node_140087170
{
    void* pNext;                        // 0x00
    int nKey;                           // 0x08
    Callback_140087170 tCallback;       // 0x10
};
struct Insert_140087170
{
    Node_140087170* pNode;
    void* pBucket;
    bool bInserted;
    void* pExtra;
};
struct Entry_140087940
{
    unsigned char pad00[0x28];
    int nTarget;    // 0x28
};

Head_1415ADA70* sub_00000001400891E0();   // 0x00000001400891E0
Insert_140087170* sub_000000014008ADD0(Head_1415ADA70* pHead, Insert_140087170* pResult, U64 nSlot, int* pId);   // 0x000000014008ADD0
void sub_000000014008B000(Callback_140087170* pTo, Callback_140087170* pFrom);   // 0x000000014008B000
Entry_140087940* sub_00000001400893F0(int nId);   // 0x00000001400893F0
// iblis: differs the entry's forward id is read here
void sub_00000001400892B0(int nId);   // 0x00000001400892B0

struct Handle_140087170
{
    int nId;
};

// 0x0000000140087170
Handle_140087170* sub_0000000140087170(Handle_140087170* pHandle, void* pCapture)
{
    Handle_140087170 tNew;
    {
        Callback_140087170 tCallback;
        tCallback.nWord = reinterpret_cast<U64>(g_0000000141718808);
        tCallback.nStorage0 = reinterpret_cast<U64>(pCapture);
        Head_1415ADA70* pHead = sub_00000001400891E0();
        U64 nFree = pHead->nFree;
        unsigned long nSlot;
        _BitScanForward64(&nSlot, nFree);
        nFree &= ~(1ull << nSlot);
        pHead->nFree = nFree;
        int nId = nSlot + 1;
        Insert_140087170 tResult;
        sub_000000014008ADD0(pHead, &tResult, nSlot, &nId);
        Node_140087170* pNode = tResult.pNode;
        sub_000000014008B000(&pNode->tCallback, &tCallback);
        tNew.nId = pNode->nKey;
    }
    if (!pHandle->nId)
    {
        int nOld = pHandle->nId;
        pHandle->nId = 0;
        sub_00000001400892B0(nOld);
        pHandle->nId = tNew.nId;
    }
    else
    {
        Entry_140087940* pEntry = sub_00000001400893F0(pHandle->nId);
        while (pEntry->nTarget)
            pEntry = sub_00000001400893F0(pEntry->nTarget);
        pEntry->nTarget = tNew.nId;
    }
    tNew.nId = 0;
    sub_00000001400892B0(tNew.nId);
    return pHandle;
}
