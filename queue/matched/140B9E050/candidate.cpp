extern "C" unsigned char _InterlockedCompareExchange128(long long volatile* pDestination, long long nExchangeHigh, long long nExchangeLow, long long* pComparandResult);
#pragma intrinsic(_InterlockedCompareExchange128)

// A string with a 16-byte buffer of its own; the top bit of the capacity says the storage is not owned.
struct String_140B9E050
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aBuffer[0x10];                     // 0x18

    String_140B9E050() : pData(aBuffer), nCapacity(0x800000000000000FULL) { nSize = 0; aBuffer[0] = 0; }
};

template <class T>
struct Optional_140B9E050
{
    union
    {
        char aValue[sizeof(T)];
        unsigned long long nAlign;
    };
    bool bHasValue;

    Optional_140B9E050() : bHasValue(false) {}
};

struct Timestamp_140127C40
{
    unsigned long long nNanoseconds;
    Timestamp_140127C40(unsigned long long n) : nNanoseconds(n) {}
};
Timestamp_140127C40 sub_0000000140127C40();   // 0x0000000140127C40

struct Key_140B9E050
{
    unsigned long long nId;                 // 0x00
    String_140B9E050 tName;                 // 0x08
};

struct Object_140B89DF0;
void sub_0000000140B89DF0(Object_140B89DF0* pThis);   // 0x0000000140B89DF0

// One queued event, stamped with the time it was made.
struct Event_140B9E050
{
    int nType;                                          // 0x00
    Key_140B9E050 tKey;                                 // 0x08
    Optional_140B9E050<unsigned long long> tOptional38; // 0x38
    Optional_140B9E050<String_140B9E050> tOptional48;   // 0x48
    Optional_140B9E050<unsigned long long> tOptional78; // 0x78
    Optional_140B9E050<String_140B9E050> tOptional88;   // 0x88
    String_140B9E050 tText;                             // 0xB8
    Timestamp_140127C40 tTime;                          // 0xE0
    bool bFlagE8;                                       // 0xE8
    bool bFlagE9;                                       // 0xE9

    Event_140B9E050() : nType(0), tKey(), tTime(sub_0000000140127C40()), bFlagE8(false), bFlagE9(false) {}
    ~Event_140B9E050() { sub_0000000140B89DF0((Object_140B89DF0*)this); }
};

struct Node_140B9E050;
struct Tagged_140B9E050
{
    Node_140B9E050* pNode;                  // 0x00
    long long nTag;                         // 0x08
};
inline Tagged_140B9E050 Load_140B9E050(Tagged_140B9E050* p)
{
    Tagged_140B9E050 t = {};
    _InterlockedCompareExchange128((long long volatile*)p, 0, 0, (long long*)&t);
    return t;
}
struct alignas(16) Node_140B9E050
{
    Tagged_140B9E050 tNext;                 // 0x00
    char aValue[0xF0];                      // 0x10
    Object_140B89DF0* Value() { return (Object_140B89DF0*)aValue; }
};

struct Node_140B915F0;
struct Head_140B915F0;
void sub_0000000140B915F0(Head_140B915F0* pHead, Node_140B915F0* pNode);   // 0x0000000140B915F0
struct Pool140B90240;
void sub_0000000140B90240(Pool140B90240* pThis);   // 0x0000000140B90240

struct Queue_140B9E320
{
    bool sub_0000000140B9E320(Object_140B89DF0* pOut);   // 0x0000000140B9E320
};

// The blocks the queue's nodes come from.
struct Pool_140B9E050
{
    char aBlocks[0x10];                     // 0x00
    char tFree[0x10];                       // 0x10

    ~Pool_140B9E050() { sub_0000000140B90240((Pool140B90240*)this); }
    void Free(Node_140B9E050* pNode)
    {
        sub_0000000140B89DF0(pNode->Value());
        if (pNode)
            sub_0000000140B915F0((Head_140B915F0*)tFree, (Node_140B915F0*)pNode);
    }
};

struct Queue_140B9E050
{
    alignas(16) Tagged_140B9E050 tTail;     // 0x00
    alignas(16) Tagged_140B9E050 tHead;     // 0x10
    Pool_140B9E050 tPool;                   // 0x20

    ~Queue_140B9E050();   // 0x0000000140B9E050
};

// Empties the queue, then gives back the dummy node it always keeps.
// 0x0000000140B9E050
Queue_140B9E050::~Queue_140B9E050()
{
    {
        Event_140B9E050 tEvent;
        while (((Queue_140B9E320*)this)->sub_0000000140B9E320((Object_140B89DF0*)&tEvent))
            ;
    }
    tPool.Free(Load_140B9E050(&tHead).pNode);
}
