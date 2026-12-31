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

__declspec(noalias) unsigned long long sub_000000014005F960(unsigned long long pKey, unsigned long long nKeyLength);   // 0x000000014005F960
// iblis: differs the original was built knowing that this hash writes nothing but its own locals; noalias says the same, and only when the key isn't a pointer
__forceinline unsigned long long HashText(const void* p, unsigned long long n) { return sub_000000014005F960((unsigned long long)p, n); }

struct String_140C2E2D0
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
};
struct Node_140C2E2D0;
struct Node_140C2E2D0;
struct String_140C2E2D0;
__declspec(noalias) Node_140C2E2D0** sub_0000000140064A60(unsigned long long nIndex, unsigned long long pBucket, unsigned long long pKey);   // 0x0000000140064A60
// iblis: differs the original was built knowing that this search only reads the map and the key; noalias says the same, and only when the addresses aren't pointers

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
    char unk0x50[0x158 - 0x50];
    unsigned long long nBucketCount;        // 0x158
    Node_1412F8E40** ppBuckets;             // 0x160

    struct Iterator
    {
        Node_1412F8E40* pNode;
        Node_1412F8E40** ppBucket;
        Node_1412F8E40** ppEnd;
        __forceinline Iterator(Node_1412F8E40* p, Node_1412F8E40** pp, Node_1412F8E40** ppLast) : pNode(p), ppBucket(pp), ppEnd(ppLast) {}
    };
    __forceinline Iterator End() const { return Iterator(nullptr, ppBuckets + nBucketCount, ppBuckets + nBucketCount); }
    __forceinline Iterator Find(const String_140C2E2D0& tKey) const
    {
        Node_1412F8E40** const ppList = ppBuckets;
        if (!ppList)
            return End();
        const unsigned long long nIndex = HashText(tKey.pData, tKey.nSize) & (nBucketCount - 1);
        Node_1412F8E40** const ppFound = &ppList[nIndex];
        // The search never reads its first argument, and the original doesn't set it: its value there isn't known.
        Node_1412F8E40* const pNode = *(Node_1412F8E40**)sub_0000000140064A60(0, (unsigned long long)ppFound, (unsigned long long)&tKey);
        if (!pNode)
            return End();
        return Iterator(pNode, ppFound, ppBuckets + nBucketCount);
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
    const auto it = pThis->Find(*pRequest->pKey);
    Node_1412F8E40* const pNode = it.pNode;
    if (!pNode)
        return;
    pThis->tListener.OnValue(pNode->pValue, *pRequest->ppArg);
}
