typedef unsigned long long uint64_t;

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

uint64_t sub_0000000140064860(const void* key, uint64_t len);   // 0x0000000140064860

struct String_140CA9E50
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
};
struct Node_140CA9E50;
Node_140CA9E50** sub_0000000140069FB0(unsigned long long nIndex, Node_140CA9E50** ppBucket, const String_140CA9E50* pKey);   // 0x0000000140069FB0

extern void* g_00000001418109F8[];   // 0x00000001418109F8

// A text sink: the vtable, an owned-or-inline string and one more word.
struct Sink_141387AB0
{
    const void* pVTable;                    // 0x00
    char* pData;                            // 0x08
    unsigned long long nSize;               // 0x10
    long long nCapacity;                    // 0x18 (top bit: storage not owned)
    char aBuffer[16];                       // 0x20
    void* pExtra;                           // 0x30

    __forceinline Sink_141387AB0()
    {
        pData = aBuffer;
        pVTable = (const void*)g_00000001418109F8;
        nCapacity = (long long)0x800000000000000Full;
        nSize = 0;
        aBuffer[0] = 0;
        pExtra = 0;
    }
    __forceinline ~Sink_141387AB0()
    {
        pVTable = (const void*)g_00000001418109F8;
        if (nCapacity >= 0)
        {
            void* pBuffer = pData;
            sub_0000000140BB4BD0()->Free(pBuffer);
        }
    }
};

struct Callable_141387AB0
{
    virtual void Slot0();
    virtual void Invoke(void** ppResult, Sink_141387AB0* pSink);   // +0x08
};

union Tagged_141387AB0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};

struct Node_141387AB0
{
    Node_141387AB0* pNext;                  // 0x00
    char unk0x08[0x30 - 0x08];
    void* pValue;                           // 0x30
};

struct Listener_141387AB0
{
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void OnValue(void* pValue, void* pArg);   // +0x38
};

struct Request_141387AB0
{
    char unk0x00[0x38];
    void** ppArg;                           // 0x38
    const String_140CA9E50* pKey;           // 0x40
};

struct Object_141387AB0
{
    char unk0x00[0x48];
    Listener_141387AB0 tListener;            // 0x48
    char unk0x50[0x150 - 0x50];
    unsigned long long nBucketCount;        // 0x150
    Node_141387AB0** ppBuckets;             // 0x158

    __forceinline Node_141387AB0* Find(const String_140CA9E50* pKey)
    {
        Node_141387AB0** ppTable = ppBuckets;
        if (!ppTable)
            return 0;
        Node_141387AB0** ppBucket = &ppTable[(nBucketCount - 1) & sub_0000000140064860(pKey->pData, pKey->nSize)];
        return *reinterpret_cast<Node_141387AB0**>(sub_0000000140069FB0(0, reinterpret_cast<Node_140CA9E50**>(ppBucket), pKey));
    }
};

// Runs the request's callback into a scratch text sink, then, when the request's key is in the object's map, hands the
// entry's value and the request's argument to the object's listener.
// 0x0000000141387AB0
void sub_0000000141387AB0(Object_141387AB0* pThis, Request_141387AB0* pRequest, Tagged_141387AB0* pCallback)
{
    {
        void* pResult = 0;
        Sink_141387AB0 tSink;
        Callable_141387AB0* pCallable = pCallback->bHeap ? (Callable_141387AB0*)(pCallback->nValue & ~1ull) : (Callable_141387AB0*)pCallback;
        pCallable->Invoke(&pResult, &tSink);
    }
    Node_141387AB0* pNode = pThis->Find(pRequest->pKey);
    if (!pNode)
        return;
    pThis->tListener.OnValue(pNode->pValue, *pRequest->ppArg);
}
