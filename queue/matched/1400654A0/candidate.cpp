// iblis: std:c++17
extern "C" unsigned char _BitScanForward64(unsigned long* pIndex, unsigned long long nMask);
#pragma intrinsic(_BitScanForward64)

struct IPayload_14008F8C0
{
    virtual void Destroy(int nFlags);
};
union Tagged14005F1C0 { unsigned char bHeap : 1; unsigned long long nValue; };
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0
extern int g_00000001419D33C4;   // 0x00000001419D33C4
extern int g_0000000141ECE418;   // 0x0000000141ECE418
extern short g_00000001419E8994;   // 0x00000001419E8994
extern int g_0000000141EDE3E0;   // 0x0000000141EDE3E0
extern void* g_0000000141EDBBD0;   // 0x0000000141EDBBD0
extern int g_0000000141EDBBD8;   // 0x0000000141EDBBD8
extern int g_00000001419D40E4;   // 0x00000001419D40E4
struct Point_14084C440;
typedef float (*Evaluate_14084C440)(const Point_14084C440*);
extern Evaluate_14084C440 g_0000000141EFC160;   // 0x0000000141EFC160
extern void* g_00000001417179D0[];   // 0x00000001417179D0
int sub_00000001406CDBD0();   // 0x00000001406CDBD0
void sub_0000000140250B30();   // 0x0000000140250B30

// A callable: a function object of up to 40 bytes stored in place, or a pointer to one on the heap.
struct Callable_14008B000
{
    unsigned long long nValue;              // 0x00
    void* aStorage[4];                      // 0x08

    __forceinline Callable_14008B000() {}
    __forceinline Callable_14008B000(void** pVtbl, void* pValue)
    {
        aStorage[0] = (void*)pValue;
        *(void***)this = pVtbl;
    }
    __forceinline ~Callable_14008B000()
    {
        IPayload_14008F8C0* pObject = (*(unsigned char*)&nValue & 1) ? (IPayload_14008F8C0*)(nValue & ~1ull) : (IPayload_14008F8C0*)this;
        if (pObject)
        {
            pObject->Destroy(0);
            sub_000000014005F1C0((Tagged14005F1C0*)this);
        }
    }
    Callable_14008B000& operator=(Callable_14008B000&& source);   // 0x000000014008B000
};

struct Step_1400893F0;
void* sub_00000001400893F0(unsigned int nKey);   // 0x00000001400893F0
void sub_00000001400892B0(int nId);   // 0x00000001400892B0

// A step that waits, by its id; it owns the callback under that id.
struct Handle_1400892B0
{
    int nId;                                // 0x00

    __forceinline Handle_1400892B0() : nId(0) {}
    __forceinline explicit Handle_1400892B0(int n) : nId(n) {}
    __forceinline Handle_1400892B0(Handle_1400892B0&& tOther) : nId(tOther.nId) { tOther.nId = 0; }
    __forceinline ~Handle_1400892B0() { Reset(); }
    __forceinline Handle_1400892B0& Then(Handle_1400892B0 tNext) { return Append(static_cast<Handle_1400892B0&&>(tNext)); }
    __forceinline Handle_1400892B0& Then3(Handle_1400892B0 tNext) { Append(static_cast<Handle_1400892B0&&>(tNext)); return *this; }
    __forceinline Handle_1400892B0 Then2(Handle_1400892B0&& tIn) { return Handle_1400892B0(static_cast<Handle_1400892B0&&>(Then3(static_cast<Handle_1400892B0&&>(tIn)))); }
    __forceinline void Reset()
    {
        const int nOld = nId;
        nId = 0;
        sub_00000001400892B0(nOld);
    }
    __forceinline Handle_1400892B0& operator=(Handle_1400892B0&& tOther)
    {
        const int nNew = tOther.nId;
        tOther.nId = 0;
        Reset();
        nId = nNew;
        return *this;
    }
    __forceinline Handle_1400892B0 TakeNext();
    __forceinline Handle_1400892B0& Append(Handle_1400892B0&& tNext);
};
// What is stored under an id: the callback and the step after it.
struct Entry_1400893F0
{
    Callable_14008B000 tCallback;           // 0x00
    Handle_1400892B0 tNext;                 // 0x28
};
__forceinline Handle_1400892B0 Handle_1400892B0::TakeNext()
{
    Entry_1400893F0* pEntry = (Entry_1400893F0*)sub_00000001400893F0(nId);
    if (!pEntry)
        return Handle_1400892B0();
    Handle_1400892B0 tNext(static_cast<Handle_1400892B0&&>(pEntry->tNext));
    return Handle_1400892B0(static_cast<Handle_1400892B0&&>(tNext));
}
__forceinline Handle_1400892B0& Handle_1400892B0::Append(Handle_1400892B0&& tNew)
{
    if (!nId)
    {
        *this = static_cast<Handle_1400892B0&&>(tNew);
        return *this;
    }
    Entry_1400893F0* pEntry = (Entry_1400893F0*)sub_00000001400893F0(nId);
    while (pEntry->tNext.nId)
        pEntry = (Entry_1400893F0*)sub_00000001400893F0(pEntry->tNext.nId);
    pEntry->tNext.nId = tNew.nId;
    tNew.nId = 0;
    return *this;
}

struct Node_14008ADD0
{
    Node_14008ADD0* pNext;                  // 0x00
    unsigned int nKey;                      // 0x08
    Entry_1400893F0 tValue;                 // 0x10
};
struct InsertResult_14008ADD0
{
    Node_14008ADD0* pNode;                  // 0x00
    Node_14008ADD0** ppBucket;              // 0x08
    Node_14008ADD0** ppEnd;                 // 0x10
    bool bInserted;                         // 0x18
};
struct EmplaceTag_14008ADD0 {};
struct EmplaceValue_14008ADD0 {};
struct Map_14008ADD0
{
    InsertResult_14008ADD0 sub_000000014008ADD0(EmplaceTag_14008ADD0 tTag, const unsigned int& nKeyRef, EmplaceValue_14008ADD0 tValue);   // 0x000000014008ADD0
};
struct Head_1415ADA70;
Head_1415ADA70* sub_00000001400891E0();   // 0x00000001400891E0

// The callbacks under way, by id, and the ids that are free.
struct Callbacks_1400AED90
{
    char tMap[0x20];                        // 0x00
    unsigned long long nFree;               // 0x20

    __forceinline int Add(Callable_14008B000&& tCallback)
    {
        unsigned long nBit;
        _BitScanForward64(&nBit, nFree);
        nFree &= ~(1ull << nBit);
        const unsigned int nKey = nBit + 1;
        const InsertResult_14008ADD0 tResult = ((Map_14008ADD0*)tMap)->sub_000000014008ADD0(EmplaceTag_14008ADD0{}, nKey, EmplaceValue_14008ADD0{});
        Node_14008ADD0* const pNode = tResult.pNode;
        pNode->tValue.tCallback = static_cast<Callable_14008B000&&>(tCallback);
        return pNode->nKey;
    }
};
__forceinline Handle_1400892B0 Start_1400AED90(Callable_14008B000&& tCallback)
{
    return Handle_1400892B0(reinterpret_cast<Callbacks_1400AED90*>(sub_00000001400891E0())->Add(static_cast<Callable_14008B000&&>(tCallback)));
}

typedef Handle_1400892B0 (*Start_141717BD0)();
extern Start_141717BD0 g_0000000141717BD0[];   // 0x0000000141717BD0

struct Inner_14006C9F0
{
    void* pValue;                           // 0x00

    Handle_1400892B0 Add(Handle_1400892B0 tIn);
};

// 0x00000001400654A0
Handle_1400892B0 Inner_14006C9F0::Add(Handle_1400892B0 tIn)
{
    if (g_00000001419D33C4)
    {
        const Start_141717BD0 pfnStart = g_0000000141717BD0[g_00000001419D33C4];
        return pfnStart().Then2(static_cast<Handle_1400892B0&&>(tIn));
    }
    sub_00000001406CDBD0();
    sub_0000000140250B30();
    if (g_0000000141ECE418)
    {
        g_0000000141ECE418 = 0;
        g_00000001419E8994 = 1;
        g_0000000141EDE3E0 = 0;
        g_0000000141EDBBD0 = nullptr;
        g_0000000141EDBBD8 = 0;
    }
    g_0000000141EFC160 = nullptr;
    if (g_00000001419D40E4)
        return tIn.TakeNext();
    Handle_1400892B0 tNew(Start_1400AED90(Callable_14008B000(g_00000001417179D0, pValue)));
    tNew.Append(tIn.TakeNext());
    return Handle_1400892B0(static_cast<Handle_1400892B0&&>(tNew));
}
