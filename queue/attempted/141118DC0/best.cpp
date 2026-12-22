#include <new>
struct _RTL_CRITICAL_SECTION { char aData[0x28]; };
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(_RTL_CRITICAL_SECTION* pSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(_RTL_CRITICAL_SECTION* pSection);
typedef unsigned long long size_t;

struct PayloadInfo_14008F8C0
{
    size_t nSize;                           // 0x00
    size_t nAlign;                          // 0x08
    bool bInline;                           // 0x10
};

struct IPayload_14008F8C0
{
    virtual void Destroy(int nFlags);
    virtual void Unknown08();
    virtual void GetInfo(PayloadInfo_14008F8C0* pInfo);
    virtual void MoveTo(void* pWhere);
};

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0


struct UIntHashNode_14008B260
{
    UIntHashNode_14008B260* pNext;                  // +0x00
    unsigned int nKey;                              // +0x08
};
struct UIntHashTable_14008B260
{
    unsigned long long nBucketCount;                // +0x00
    UIntHashNode_14008B260** ppBuckets;             // +0x08
    unsigned long long nSize;                       // +0x10
    float fMaxLoadFactor;                           // +0x18
};
struct Node_1410ECA30 : UIntHashNode_14008B260
{
    unsigned long long aPayload[5];         // 0x10, moved by 0x14006B8F0
};
struct Entry_1410ECA30
{
    unsigned int nKey;                      // 0x00
    unsigned long long aPayload[5];         // 0x08
};
unsigned long long* sub_000000014006B8F0(unsigned long long* pTo, const unsigned long long* pFrom);   // 0x000000014006B8F0
struct HashSet_1410ECA30 : UIntHashTable_14008B260
{
    struct InsertResult_1410ECA30 sub_00000001410ECA30(Entry_1410ECA30& tEntry);   // 0x00000001410ECA30
};
struct Iterator_1410ECA30
{
    Iterator_1410ECA30(UIntHashNode_14008B260* pN, UIntHashNode_14008B260** ppB, UIntHashNode_14008B260** ppE) : pNode(pN), ppBucket(ppB), ppEnd(ppE) {}
    UIntHashNode_14008B260* pNode;                  // 0x00
    UIntHashNode_14008B260** ppBucket;              // 0x08
    UIntHashNode_14008B260** ppEnd;                 // 0x10
};
struct InsertResult_1410ECA30
{
    InsertResult_1410ECA30(const Iterator_1410ECA30& it, bool b) : tIt(it), bInserted(b) {}
    Iterator_1410ECA30 tIt;                 // 0x00
    bool bInserted;                         // 0x18
};


// Bit 0 set: the slot holds a heap pointer (1 alone is empty); clear: the object lives in the slot itself.
struct Slot_14008F8C0
{
    unsigned long long nValue;

    IPayload_14008F8C0* Get()
    {
        return (*(unsigned char*)&nValue & 1) ? (IPayload_14008F8C0*)(nValue & ~1ull) : (IPayload_14008F8C0*)this;
    }
};

extern void* g_0000000141798A38[];   // 0x0000000141798A38
extern void* g_00000001417BD5B0[];   // 0x00000001417BD5B0

// A callback: a tagged slot (bit 0 set: a heap pointer, 1 alone is empty; clear: the object lives in place).
struct Function_141118DC0
{
    union
    {
        unsigned long long nValue;
        unsigned char bHeap : 1;
    };
    unsigned long long aBuffer[4];

    bool IsEmpty() const { return bHeap && !(nValue & ~1ull); }
};

// A signal: the next connection id, the connected callbacks by id and the lock that guards them.
struct Signal_141118DC0
{
    int nNextId;                            // 0x00
    HashSet_1410ECA30 tSlots;               // 0x08
    _RTL_CRITICAL_SECTION tLock;            // 0x28
};

struct Handle_141118DC0
{
    Signal_141118DC0* pSignal;
    int nId;
};

// A connection: empty (only the vtable) or the signal and the callback's id.
struct Connection_141118DC0
{
    void** pVtbl;
    Handle_141118DC0 tHandle;

    Connection_141118DC0(const Handle_141118DC0& tHandleIn) : tHandle(tHandleIn) { pVtbl = g_00000001417BD5B0; }
};

// Connects the callback under the signal's lock with the next id.
inline Connection_141118DC0* Connect_141118DC0(Signal_141118DC0* pSignal, Connection_141118DC0* pOut, Function_141118DC0* pCallback)
{
    EnterCriticalSection(&pSignal->tLock);
    int nId = pSignal->nNextId++;
    Entry_1410ECA30 tEntry;
    tEntry.nKey = nId;
    sub_000000014006B8F0(tEntry.aPayload, &pCallback->nValue);
    pSignal->tSlots.sub_00000001410ECA30(tEntry);
    Slot_14008F8C0* pSlot = reinterpret_cast<Slot_14008F8C0*>(tEntry.aPayload);
    if (IPayload_14008F8C0* pPayload = pSlot->Get())
    {
        pPayload->Destroy(0);
        sub_000000014005F1C0(reinterpret_cast<Tagged14005F1C0*>(tEntry.aPayload));
    }
    LeaveCriticalSection(&pSignal->tLock);
    Handle_141118DC0 tHandle;
    tHandle.pSignal = pSignal;
    tHandle.nId = nId;
    new (pOut) Connection_141118DC0(tHandle);
    return pOut;
}

struct Owner_141118DC0
{
    Signal_141118DC0 tSignal;               // 0x00

    Connection_141118DC0* sub_0000000141118DC0(Connection_141118DC0* pOut, Function_141118DC0* pCallback);
};

// Connects the callback to the signal under its lock with the next id and returns the connection; an empty callback
// gives an empty connection.
// 0x0000000141118DC0
Connection_141118DC0* Owner_141118DC0::sub_0000000141118DC0(Connection_141118DC0* pOut, Function_141118DC0* pCallback)
{
    Signal_141118DC0* pSignal = &tSignal;
    if (!reinterpret_cast<Slot_14008F8C0*>(pCallback)->Get())
    {
        pOut->pVtbl = g_0000000141798A38;
        return pOut;
    }
    return Connect_141118DC0(pSignal, pOut, pCallback);
}
