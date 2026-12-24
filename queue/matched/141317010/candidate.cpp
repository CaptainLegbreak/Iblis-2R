// Empties the web server's three hash maps, keeping their bucket arrays.
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
inline void FreeMemory_141317010(void* pMemory)
{
    sub_0000000140B3AC60()->Free(pMemory);
}

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70
struct ICallable_141317010
{
    virtual void Destroy(int nFlags);
};
// A callback slot: bit 0 set means a heap pointer (1 alone is empty), clear means the object lives in the slot.
struct Callback_141317010
{
    union { unsigned long long nValue; unsigned char bHeap : 1; };
    unsigned long long aStorage[4];

    ICallable_141317010* Get() { return bHeap ? (ICallable_141317010*)(nValue & ~1ull) : (ICallable_141317010*)this; }
    ~Callback_141317010()
    {
        ICallable_141317010* pObject = Get();
        if (pObject)
        {
            pObject->Destroy(0);
            sub_000000014005EF70((Tagged14005F1C0*)this);
        }
    }
};

struct Record_13A7D40;
void sub_0000000141319000(Record_13A7D40** owner);   // 0x0000000141319000
struct Owner_141319730;
void sub_0000000141319730(Owner_141319730* pThis);   // 0x0000000141319730
// iblis: differs its matched body takes three arguments it does not use

struct Value178_141317010
{
    unsigned long long aWords[1];
    ~Value178_141317010() { sub_0000000141319730((Owner_141319730*)this); }
};
struct Route_141317010
{
    unsigned long long nKey;
    Record_13A7D40* pRecord;
    ~Route_141317010() { sub_0000000141319000(&pRecord); }
};
struct Protocol_141317010
{
    unsigned long long nKey;
    Callback_141317010 tCallback;
};
template <class T> struct Node_141317010
{
    Node_141317010* pNext;                  // 0x00
    T tValue;                               // 0x08
};
template <class T> struct Map_141317010
{
    unsigned long long nBucketCount;        // 0x00
    Node_141317010<T>** ppBuckets;          // 0x08
    unsigned long long nSize;               // 0x10
    float fMaxLoadFactor;                   // 0x18

    void Clear()
    {
        if (ppBuckets)
        {
            for (unsigned long long i = 0; i < nBucketCount; ++i)
            {
                Node_141317010<T>* pNode = ppBuckets[i];
                while (pNode)
                {
                    Node_141317010<T>* pNext = pNode->pNext;
                    pNode->tValue.~T();
                    FreeMemory_141317010(pNode);
                    pNode = pNext;
                }
                ppBuckets[i] = nullptr;
            }
        }
        nSize = 0;
    }
};

struct Server_141317010
{
    char unk0x000[0xD0];
    Map_141317010<Route_141317010> tRoutes;         // 0x0D0
    char unk0x0F0[0x178 - 0xF0];
    Map_141317010<Value178_141317010> tMap178;      // 0x178
    Map_141317010<Protocol_141317010> tProtocols;   // 0x198
};

// 0x0000000141317010
void sub_0000000141317010(Server_141317010* pServer)
{
    pServer->tMap178.Clear();
    pServer->tRoutes.Clear();
    pServer->tProtocols.Clear();
}
