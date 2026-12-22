typedef unsigned long long size_t;
struct RTL_CRITICAL_SECTION_1410EB7E0 { unsigned char aOpaque[0x28]; };
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(RTL_CRITICAL_SECTION_1410EB7E0* pSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(RTL_CRITICAL_SECTION_1410EB7E0* pSection);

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
unsigned long long* sub_000000014006B8F0(unsigned long long* pTo, const unsigned long long* pFrom);   // 0x000000014006B8F0
// iblis: differs it returns pTo; the callers seen so far ignore it
struct Slot_14008F8C0
{
    unsigned long long nValue;

    IPayload_14008F8C0* Get()
    {
        return (*(unsigned char*)&nValue & 1) ? (IPayload_14008F8C0*)(nValue & ~1ull) : (IPayload_14008F8C0*)this;
    }
};

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
struct Allocator_1410ECA30;
typedef void* (*AllocFn_1410ECA30)(Allocator_1410ECA30* pThis, unsigned long long nSize, unsigned long long nAlignment);
struct AllocatorVtbl_1410ECA30
{
    void* pfnSlot0;                         // 0x00
    AllocFn_1410ECA30 pfnAlloc;             // 0x08
};
struct Allocator_1410ECA30
{
    AllocatorVtbl_1410ECA30* pVtbl;         // 0x00
};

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

void sub_0000000140097280(UIntHashTable_14008B260* pTable, unsigned long long nBucketCount);   // 0x0000000140097280

static inline unsigned long long Hash_1410ECA30(unsigned int nKey)
{
    unsigned long long nHash = nKey;
    nHash *= 0xff51afd7ed558ccdull;
    nHash ^= nHash >> 33;
    nHash *= 0xc4ceb9fe1a85ec53ull;
    nHash ^= nHash >> 33;
    return nHash;
}


struct Registry_1410EB7E0
{
    unsigned int nNextId;                   // 0x00
    HashSet_1410ECA30 tListeners;           // 0x08
    RTL_CRITICAL_SECTION_1410EB7E0 tLock;   // 0x28
};
extern const void* const g_0000000141798A38[];   // 0x0000000141798A38
extern const void* const g_00000001417BD5B0[];   // 0x00000001417BD5B0
struct Disconnect_1410EB7E0
{
    Registry_1410EB7E0* pRegistry;          // 0x00
    unsigned int nId;                       // 0x08
};
struct Handle_1410EB7E0
{
    const void* const* pVtbl;               // 0x00
    Disconnect_1410EB7E0 tData;             // 0x08
};
struct Owner_1410EB7E0
{
    unsigned char aUnk0[0xA8];
    Registry_1410EB7E0 tRegistry;           // 0xA8
    Handle_1410EB7E0 sub_00000001410EB7E0(Slot_14008F8C0& tCallback);
};

// Registers the callback under a new id and returns a handle that removes it again; an empty callback gets a
// handle that does nothing.
// 0x00000001410EB7E0
Handle_1410EB7E0 Owner_1410EB7E0::sub_00000001410EB7E0(Slot_14008F8C0& tCallback)
{
    Handle_1410EB7E0 tHandle;
    Registry_1410EB7E0* pRegistry = &tRegistry;
    if (!tCallback.Get())
    {
        tHandle.pVtbl = g_0000000141798A38;
        return tHandle;
    }
    EnterCriticalSection(&pRegistry->tLock);
    unsigned int nId = pRegistry->nNextId;
    Entry_1410ECA30 tEntry;
    tEntry.nKey = nId;
    pRegistry->nNextId = nId + 1;
    sub_000000014006B8F0(tEntry.aPayload, &tCallback.nValue);
    pRegistry->tListeners.sub_00000001410ECA30(tEntry);
    Slot_14008F8C0* pSlot = (Slot_14008F8C0*)tEntry.aPayload;
    if (IPayload_14008F8C0* pObject = pSlot->Get())
    {
        pObject->Destroy(0);
        sub_000000014005F1C0((Tagged14005F1C0*)pSlot);
    }
    LeaveCriticalSection(&pRegistry->tLock);
    Disconnect_1410EB7E0 tData;
    tData.pRegistry = pRegistry;
    tData.nId = nId;
    tHandle.tData = tData;
    tHandle.pVtbl = g_00000001417BD5B0;
    return tHandle;
}
