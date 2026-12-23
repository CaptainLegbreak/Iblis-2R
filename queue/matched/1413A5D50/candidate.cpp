// Empties the web server's three hash maps, keeping their bucket arrays.
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
inline void FreeMemory_1413A5D50(void* pMemory)
{
    sub_0000000140BB4BD0()->Free(pMemory);
}

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0
struct ICallable_1413A5D50
{
    virtual void Destroy(int nFlags);
};
// A callback slot: bit 0 set means a heap pointer (1 alone is empty), clear means the object lives in the slot.
struct Callback_1413A5D50
{
    union { unsigned long long nValue; unsigned char bHeap : 1; };
    unsigned long long aStorage[4];

    ICallable_1413A5D50* Get() { return bHeap ? (ICallable_1413A5D50*)(nValue & ~1ull) : (ICallable_1413A5D50*)this; }
    ~Callback_1413A5D50()
    {
        ICallable_1413A5D50* pObject = Get();
        if (pObject)
        {
            pObject->Destroy(0);
            sub_000000014005F1C0((Tagged14005F1C0*)this);
        }
    }
};

struct Record_13A7D40;
void sub_00000001413A7D40(Record_13A7D40** owner);   // 0x00000001413A7D40
struct Owner_1413A8470;
void sub_00000001413A8470(Owner_1413A8470* pThis);   // 0x00000001413A8470
// iblis: differs its matched body takes three arguments it does not use

struct Value178_1413A5D50
{
    unsigned long long aWords[1];
    ~Value178_1413A5D50() { sub_00000001413A8470((Owner_1413A8470*)this); }
};
struct Route_1413A5D50
{
    unsigned long long nKey;
    Record_13A7D40* pRecord;
    ~Route_1413A5D50() { sub_00000001413A7D40(&pRecord); }
};
struct Protocol_1413A5D50
{
    unsigned long long nKey;
    Callback_1413A5D50 tCallback;
};
template <class T> struct Node_1413A5D50
{
    Node_1413A5D50* pNext;                  // 0x00
    T tValue;                               // 0x08
};
template <class T> struct Map_1413A5D50
{
    unsigned long long nBucketCount;        // 0x00
    Node_1413A5D50<T>** ppBuckets;          // 0x08
    unsigned long long nSize;               // 0x10
    float fMaxLoadFactor;                   // 0x18

    void Clear()
    {
        if (ppBuckets)
        {
            for (unsigned long long i = 0; i < nBucketCount; ++i)
            {
                Node_1413A5D50<T>* pNode = ppBuckets[i];
                while (pNode)
                {
                    Node_1413A5D50<T>* pNext = pNode->pNext;
                    pNode->tValue.~T();
                    FreeMemory_1413A5D50(pNode);
                    pNode = pNext;
                }
                ppBuckets[i] = nullptr;
            }
        }
        nSize = 0;
    }
};

struct Server_1413A5D50
{
    char unk0x000[0xD0];
    Map_1413A5D50<Route_1413A5D50> tRoutes;         // 0x0D0
    char unk0x0F0[0x178 - 0xF0];
    Map_1413A5D50<Value178_1413A5D50> tMap178;      // 0x178
    Map_1413A5D50<Protocol_1413A5D50> tProtocols;   // 0x198
};

// 0x00000001413A5D50
void sub_00000001413A5D50(Server_1413A5D50* pServer)
{
    pServer->tMap178.Clear();
    pServer->tRoutes.Clear();
    pServer->tProtocols.Clear();
}
