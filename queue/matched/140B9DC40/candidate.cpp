// iblis: std:c++17
extern "C" unsigned char _InterlockedCompareExchange128(long long volatile* pDestination, long long nExchangeHigh, long long nExchangeLow, long long* pComparandResult);
#pragma intrinsic(_InterlockedCompareExchange128)

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

// A string with 16 bytes of storage of its own; a negative capacity means it does not own what it points at.
struct String_140B9DC40
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    union
    {
        long long nCapacityWord;            // 0x10
        struct
        {
            unsigned long long nCapacity : 63;
            unsigned long long bNotOwned : 1;
        };
    };
    char aBuffer[16];                       // 0x18

    String_140B9DC40() { nSize = 0; pData = aBuffer; nCapacityWord = 0x800000000000000F; pData[0] = 0; }
    ~String_140B9DC40()
    {
        if (nCapacityWord >= 0)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};

struct Optional_140B97A90
{
    unsigned long long nValue;              // 0x00
    bool bHasValue;                         // 0x08

    Optional_140B97A90() : bHasValue(false) {}
    ~Optional_140B97A90() { bHasValue = false; }
};

struct Record_140B97A90
{
    void* pUnk00;                           // 0x00
    String_140B9DC40 tString08;             // 0x08
    String_140B9DC40 tString30;             // 0x30
    String_140B9DC40 tString58;             // 0x58
    Optional_140B97A90 tOption80;           // 0x80
    Optional_140B97A90 tOption90;           // 0x90
    Optional_140B97A90 tOptionA0;           // 0xA0
    Optional_140B97A90 tOptionB0;           // 0xB0
    bool bC0;                               // 0xC0

    Record_140B97A90() : bC0(false) {}
};
void sub_0000000140B97A90(Record_140B97A90* pRecord);   // 0x0000000140B97A90

struct Node_140B9DDD0;

struct Tagged_140B9DDD0
{
    Node_140B9DDD0* pNode;                  // 0x00
    long long nTag;                         // 0x08
};

inline Tagged_140B9DDD0 Load_140B9DDD0(Tagged_140B9DDD0* p)
{
    Tagged_140B9DDD0 t = {};
    _InterlockedCompareExchange128((long long volatile*)p, 0, 0, (long long*)&t);
    return t;
}

struct alignas(16) Node_140B9DDD0
{
    Tagged_140B9DDD0 tNext;                 // 0x00
    char aValue[0xC0];                      // 0x10
    Record_140B97A90* Value() { return (Record_140B97A90*)aValue; }
};

struct Node_140B915F0;
struct Head_140B915F0;
void sub_0000000140B915F0(Head_140B915F0* pHead, Node_140B915F0* pNode);   // 0x0000000140B915F0

struct Pool140B90240;
void sub_0000000140B90240(Pool140B90240* pThis);   // 0x0000000140B90240

struct Queue_140B9DDD0
{
    alignas(16) Tagged_140B9DDD0 tTail;     // 0x00
    alignas(16) Tagged_140B9DDD0 tHead;     // 0x10
    char aPool[0x10];                       // 0x20
    char tFree[0x10];                       // 0x30

    bool sub_0000000140B9DDD0(Record_140B97A90* pOut);   // 0x0000000140B9DDD0
    void Destroy();
};

// Destroys the queue: pops and drops every value, gives the dummy node back to the free list, then destroys the node pool.
// 0x0000000140B9DC40
void Queue_140B9DDD0::Destroy()
{
    {
        Record_140B97A90 tRecord;
        while (sub_0000000140B9DDD0(&tRecord))
            ;
    }
    Node_140B9DDD0* pDummy = Load_140B9DDD0(&tHead).pNode;
    sub_0000000140B97A90(pDummy->Value());
    if (pDummy)
        sub_0000000140B915F0((Head_140B915F0*)tFree, (Node_140B915F0*)pDummy);
    sub_0000000140B90240((Pool140B90240*)aPool);
}
