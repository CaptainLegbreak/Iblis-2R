// iblis: std:c++17
extern "C" unsigned char _BitScanForward64(unsigned long* pIndex, unsigned long long nMask);
#pragma intrinsic(_BitScanForward64)

struct IPayload_14007FF80
{
    virtual void Destroy(int nFlags);
};
union Tagged14005F1C0 { unsigned char bHeap : 1; unsigned long long nValue; };
void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70

extern void* g_000000014162C000[];   // 0x000000014162C000
extern void* g_000000014162BF90[];   // 0x000000014162BF90
extern void* g_000000014162C060[];   // 0x000000014162C060
extern "C" __declspec(dllimport) unsigned long __stdcall GetTickCount();
extern unsigned long long g_0000000141DD2368;   // 0x0000000141DD2368
bool sub_00000001400735D0();   // 0x00000001400735D0
struct Handle_14007A460;
Handle_14007A460 sub_0000000140073770(Handle_14007A460 tIn);   // 0x0000000140073770

// A callable: a function object of up to 40 bytes stored in place, or a pointer to one on the heap.
struct Callable_14007BF60
{
    unsigned long long nValue;              // 0x00
    void* aStorage[4];                      // 0x08

    __forceinline Callable_14007BF60(void** pVtbl) { *(void***)this = pVtbl; }
    __forceinline Callable_14007BF60(void** pVtbl, void* pValue)
    {
        aStorage[0] = pValue;
        *(void***)this = pVtbl;
    }
    __forceinline Callable_14007BF60(void** pVtbl, int nValue)
    {
        *(int*)&aStorage[0] = nValue;
        *(void***)this = pVtbl;
    }
    __forceinline ~Callable_14007BF60()
    {
        IPayload_14007FF80* pObject = (*(unsigned char*)&nValue & 1) ? (IPayload_14007FF80*)(nValue & ~1ull) : (IPayload_14007FF80*)this;
        if (pObject)
        {
            pObject->Destroy(0);
            sub_000000014005EF70((Tagged14005F1C0*)this);
        }
    }
    Callable_14007BF60& operator=(Callable_14007BF60&& source);   // 0x000000014007BF60
};

struct Step_14007A5A0;
void* sub_000000014007A5A0(unsigned int nKey);   // 0x000000014007A5A0
void sub_000000014007A460(int nId);   // 0x000000014007A460

// A step that waits, by its id; it owns the callback under that id.
struct Handle_14007A460
{
    int nId;                                // 0x00

    __forceinline Handle_14007A460() : nId(0) {}
    __forceinline explicit Handle_14007A460(int n) : nId(n) {}
    __forceinline Handle_14007A460(Handle_14007A460&& tOther) : nId(tOther.nId) { tOther.nId = 0; }
    __forceinline ~Handle_14007A460() { Reset(); }
    __forceinline void Reset()
    {
        const int nOld = nId;
        nId = 0;
        sub_000000014007A460(nOld);
    }
    __forceinline Handle_14007A460& operator=(Handle_14007A460&& tOther)
    {
        const int nNew = tOther.nId;
        tOther.nId = 0;
        Reset();
        nId = nNew;
        return *this;
    }
    __forceinline Handle_14007A460 TakeNext();
    __forceinline Handle_14007A460& Append(Handle_14007A460&& tNext);
};
// What is stored under an id: the callback and the step after it.
struct Entry_14007A5A0
{
    Callable_14007BF60 tCallback;           // 0x00
    Handle_14007A460 tNext;                 // 0x28
};
__forceinline Handle_14007A460 Handle_14007A460::TakeNext()
{
    Entry_14007A5A0* pEntry = (Entry_14007A5A0*)sub_000000014007A5A0(nId);
    if (!pEntry)
        return Handle_14007A460();
    Handle_14007A460 tNext(static_cast<Handle_14007A460&&>(pEntry->tNext));
    return Handle_14007A460(static_cast<Handle_14007A460&&>(tNext));
}
__forceinline Handle_14007A460& Handle_14007A460::Append(Handle_14007A460&& tNew)
{
    if (!nId)
    {
        *this = static_cast<Handle_14007A460&&>(tNew);
        return *this;
    }
    Entry_14007A5A0* pEntry = (Entry_14007A5A0*)sub_000000014007A5A0(nId);
    while (pEntry->tNext.nId)
        pEntry = (Entry_14007A5A0*)sub_000000014007A5A0(pEntry->tNext.nId);
    pEntry->tNext.nId = tNew.nId;
    tNew.nId = 0;
    return *this;
}

struct Node_14007BD30
{
    Node_14007BD30* pNext;                  // 0x00
    unsigned int nKey;                      // 0x08
    Entry_14007A5A0 tValue;                 // 0x10
};
struct InsertResult_14007BD30
{
    Node_14007BD30* pNode;                  // 0x00
    Node_14007BD30** ppBucket;              // 0x08
    Node_14007BD30** ppEnd;                 // 0x10
    bool bInserted;                         // 0x18
};
struct EmplaceTag_14007BD30 {};
struct EmplaceValue_14007BD30 {};
struct Map_14007BD30
{
    InsertResult_14007BD30 sub_000000014007BD30(EmplaceTag_14007BD30 tTag, const unsigned int& nKeyRef, EmplaceValue_14007BD30 tValue);   // 0x000000014007BD30
};
struct Head_14151F380;
Head_14151F380* sub_000000014007A390();   // 0x000000014007A390

// The callbacks under way, by id, and the ids that are free.
struct Callbacks_14009DF80
{
    char tMap[0x20];                        // 0x00
    unsigned long long nFree;               // 0x20

    __forceinline int Add(Callable_14007BF60&& tCallback)
    {
        unsigned long nBit;
        _BitScanForward64(&nBit, nFree);
        nFree &= ~(1ull << nBit);
        const unsigned int nKey = nBit + 1;
        const InsertResult_14007BD30 tResult = ((Map_14007BD30*)tMap)->sub_000000014007BD30(EmplaceTag_14007BD30{}, nKey, EmplaceValue_14007BD30{});
        Node_14007BD30* const pNode = tResult.pNode;
        pNode->tValue.tCallback = static_cast<Callable_14007BF60&&>(tCallback);
        return pNode->nKey;
    }
};
__forceinline Handle_14007A460 Start_14009DF80(Callable_14007BF60&& tCallback)
{
    return Handle_14007A460(reinterpret_cast<Callbacks_14009DF80*>(sub_000000014007A390())->Add(static_cast<Callable_14007BF60&&>(tCallback)));
}

struct Step_140075C60
{
    Handle_14007A460 sub_0000000140075C60(Handle_14007A460 tIn);
};

// Starts leaving: runs what is due now, then what the front end asks for, then a wait from this moment on.
// 0x0000000140075C60
Handle_14007A460 Step_140075C60::sub_0000000140075C60(Handle_14007A460 tIn)
{
    const int nTicks = GetTickCount();
    Handle_14007A460 tChain;
    if (g_0000000141DD2368 && !sub_00000001400735D0())
    {
        Handle_14007A460 tNew(Start_14009DF80(Callable_14007BF60(g_000000014162C000, (void*)&sub_0000000140073770)));
        tChain = static_cast<Handle_14007A460&&>(tNew);
    }
    {
        Handle_14007A460 tNew(Start_14009DF80(Callable_14007BF60(g_000000014162BF90)));
        tChain.Append(static_cast<Handle_14007A460&&>(tNew));
    }
    auto fnWait = [this, nTicks](Handle_14007A460& tTo)
    {
        Handle_14007A460 tNew(Start_14009DF80(Callable_14007BF60(g_000000014162C060, nTicks)));
        tTo.Append(static_cast<Handle_14007A460&&>(tNew));
    };
    fnWait(tChain);
    tChain.Append(tIn.TakeNext());
    return Handle_14007A460(static_cast<Handle_14007A460&&>(tChain));
}
