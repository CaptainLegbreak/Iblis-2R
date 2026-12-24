typedef unsigned long long uint64_t;

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

uint64_t sub_000000014005F960(const void* key, uint64_t len);   // 0x000000014005F960

struct String_140C2E2D0
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
};
struct Node_140C2E2D0;
Node_140C2E2D0** sub_0000000140064A60(unsigned long long nIndex, Node_140C2E2D0** ppBucket, const String_140C2E2D0* pKey);   // 0x0000000140064A60

extern void* g_0000000141723B98[];   // 0x0000000141723B98

// A text sink: the vtable, an owned-or-inline string and one more word.
struct Sink_1412F8E40
{
    const void* pVTable;                    // 0x00
    char* pData;                            // 0x08
    unsigned long long nSize;               // 0x10
    long long nCapacity;                    // 0x18 (top bit: storage not owned)
    char aBuffer[16];                       // 0x20
    void* pExtra;                           // 0x30

    __forceinline Sink_1412F8E40()
    {
        pData = aBuffer;
        pVTable = (const void*)g_0000000141723B98;
        nCapacity = (long long)0x800000000000000Full;
        nSize = 0;
        aBuffer[0] = 0;
        pExtra = 0;
    }
    __forceinline ~Sink_1412F8E40()
    {
        pVTable = (const void*)g_0000000141723B98;
        if (nCapacity >= 0)
        {
            void* pBuffer = pData;
            sub_0000000140B3AC60()->Free(pBuffer);
        }
    }
};

struct Callable_1412F8E40
{
    virtual void Slot0();
    virtual void Invoke(void** ppResult, Sink_1412F8E40* pSink);   // +0x08
};

union Tagged_1412F8E40
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};

struct Node_1412F8E40
{
    Node_1412F8E40* pNext;                  // 0x00
    char unk0x08[0x30 - 0x08];
    void* pValue;                           // 0x30
};

struct Listener_1412F8E40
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

struct Request_1412F8E40
{
    char unk0x00[0x38];
    void** ppArg;                           // 0x38
    const String_140C2E2D0* pKey;           // 0x40
};

struct Object_1412F8E40
{
    char unk0x00[0x48];
    Listener_1412F8E40 tListener;            // 0x48
    char unk0x50[0x150 - 0x50];
    unsigned long long nBucketCount;        // 0x150
    Node_1412F8E40** ppBuckets;             // 0x158

    __forceinline Node_1412F8E40* Find(const String_140C2E2D0* pKey)
    {
        Node_1412F8E40** ppTable = ppBuckets;
        if (!ppTable)
            return 0;
        Node_1412F8E40** ppBucket = &ppTable[(nBucketCount - 1) & sub_000000014005F960(pKey->pData, pKey->nSize)];
        return *reinterpret_cast<Node_1412F8E40**>(sub_0000000140064A60(0, reinterpret_cast<Node_140C2E2D0**>(ppBucket), pKey));
    }
};

// Runs the request's callback into a scratch text sink, then, when the request's key is in the object's map, hands the
// entry's value and the request's argument to the object's listener.
// 0x00000001412F8E40
void sub_00000001412F8E40(Object_1412F8E40* pThis, Request_1412F8E40* pRequest, Tagged_1412F8E40* pCallback)
{
    {
        void* pResult = 0;
        Sink_1412F8E40 tSink;
        Callable_1412F8E40* pCallable = pCallback->bHeap ? (Callable_1412F8E40*)(pCallback->nValue & ~1ull) : (Callable_1412F8E40*)pCallback;
        pCallable->Invoke(&pResult, &tSink);
    }
    Node_1412F8E40* pNode = pThis->Find(pRequest->pKey);
    if (!pNode)
        return;
    pThis->tListener.OnValue(pNode->pValue, *pRequest->ppArg);
}
