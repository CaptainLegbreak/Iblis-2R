extern "C" unsigned char _InterlockedCompareExchange128(long long volatile* pDestination, long long nExchangeHigh, long long nExchangeLow, long long* pComparandResult);
#pragma intrinsic(_InterlockedCompareExchange128)

// A string with a 16-byte buffer of its own; the top bit of the capacity says the storage is not owned.
struct String_140C18D20
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aBuffer[0x10];                     // 0x18

    String_140C18D20() : pData(aBuffer), nCapacity(0x800000000000000FULL) { nSize = 0; aBuffer[0] = 0; }
};

template <class T>
struct Optional_140C18D20
{
    union
    {
        char aValue[sizeof(T)];
        unsigned long long nAlign;
    };
    bool bHasValue;

    Optional_140C18D20() : bHasValue(false) {}
};

struct Timestamp_140152CC0
{
    unsigned long long nNanoseconds;
    Timestamp_140152CC0(unsigned long long n) : nNanoseconds(n) {}
};
Timestamp_140152CC0 sub_0000000140152CC0();   // 0x0000000140152CC0

struct Key_140C18D20
{
    unsigned long long nId;                 // 0x00
    String_140C18D20 tName;                 // 0x08
};

struct Object_140C04870;
void sub_0000000140C04870(Object_140C04870* pThis);   // 0x0000000140C04870

// One queued event, stamped with the time it was made.
struct Event_140C18D20
{
    int nType;                                          // 0x00
    Key_140C18D20 tKey;                                 // 0x08
    Optional_140C18D20<unsigned long long> tOptional38; // 0x38
    Optional_140C18D20<String_140C18D20> tOptional48;   // 0x48
    Optional_140C18D20<unsigned long long> tOptional78; // 0x78
    Optional_140C18D20<String_140C18D20> tOptional88;   // 0x88
    String_140C18D20 tText;                             // 0xB8
    Timestamp_140152CC0 tTime;                          // 0xE0
    bool bFlagE8;                                       // 0xE8
    bool bFlagE9;                                       // 0xE9

    Event_140C18D20() : nType(0), tKey(), tTime(sub_0000000140152CC0()), bFlagE8(false), bFlagE9(false) {}
    ~Event_140C18D20() { sub_0000000140C04870((Object_140C04870*)this); }
};

struct Node_140C18D20;
struct Tagged_140C18D20
{
    Node_140C18D20* pNode;                  // 0x00
    long long nTag;                         // 0x08
};
inline Tagged_140C18D20 Load_140C18D20(Tagged_140C18D20* p)
{
    Tagged_140C18D20 t = {};
    _InterlockedCompareExchange128((long long volatile*)p, 0, 0, (long long*)&t);
    return t;
}
struct alignas(16) Node_140C18D20
{
    Tagged_140C18D20 tNext;                 // 0x00
    char aValue[0xF0];                      // 0x10
    Object_140C04870* Value() { return (Object_140C04870*)aValue; }
};

struct Node_140C0C2C0;
struct Head_140C0C2C0;
void sub_0000000140C0C2C0(Head_140C0C2C0* pHead, Node_140C0C2C0* pNode);   // 0x0000000140C0C2C0
struct Pool140C0AF10;
void sub_0000000140C0AF10(Pool140C0AF10* pThis);   // 0x0000000140C0AF10

struct Queue_140C18FF0
{
    bool sub_0000000140C18FF0(Object_140C04870* pOut);   // 0x0000000140C18FF0
};

// The blocks the queue's nodes come from.
struct Pool_140C18D20
{
    char aBlocks[0x10];                     // 0x00
    char tFree[0x10];                       // 0x10

    ~Pool_140C18D20() { sub_0000000140C0AF10((Pool140C0AF10*)this); }
    void Free(Node_140C18D20* pNode)
    {
        sub_0000000140C04870(pNode->Value());
        if (pNode)
            sub_0000000140C0C2C0((Head_140C0C2C0*)tFree, (Node_140C0C2C0*)pNode);
    }
};

struct Queue_140C18D20
{
    alignas(16) Tagged_140C18D20 tTail;     // 0x00
    alignas(16) Tagged_140C18D20 tHead;     // 0x10
    Pool_140C18D20 tPool;                   // 0x20

    ~Queue_140C18D20();   // 0x0000000140C18D20
};

// Empties the queue, then gives back the dummy node it always keeps.
// 0x0000000140C18D20
Queue_140C18D20::~Queue_140C18D20()
{
    {
        Event_140C18D20 tEvent;
        while (((Queue_140C18FF0*)this)->sub_0000000140C18FF0((Object_140C04870*)&tEvent))
            ;
    }
    tPool.Free(Load_140C18D20(&tHead).pNode);
}
