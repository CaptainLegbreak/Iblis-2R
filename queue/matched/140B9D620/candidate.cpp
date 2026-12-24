// A lock-free FIFO (Michael-Scott queue with tagged head and tail and a dummy node); its pop (Michael-Scott queue with tagged head and tail and a dummy node): copies
// the value out, swings the head, destroys the value left in the old dummy and returns that node to the free list.
// Returns false when the queue is empty.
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
struct String_1400357E0
{
    String_1400357E0& assign(const char* pText, unsigned long long nLength);   // 0x00000001400648B0
};

struct String_140B9D780
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10
    char aLocal[16];                        // 0x18

    String_140B9D780()
    {
        nSize = 0;
        pData = aLocal;
        nCapacity = 0x800000000000000Fll;
        aLocal[0] = 0;
    }
    String_140B9D780& operator=(const String_140B9D780& tOther)
    {
        ((String_1400357E0*)this)->assign(tOther.pData, tOther.nSize);
        return *this;
    }
    ~String_140B9D780()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};
// What the queue holds.
struct Value_140B9D780
{
    int nKind;                              // 0x00
    String_140B9D780 sSubject;              // 0x08
    String_140B9D780 sText;                 // 0x30
};

struct Node_140B9D780;

struct Tagged_140B9D780
{
    Node_140B9D780* pNode;                  // 0x00
    long long nTag;                         // 0x08

    bool operator==(const Tagged_140B9D780& t) const { return nTag == t.nTag && pNode == t.pNode; }
};

inline Tagged_140B9D780 Load_140B9D780(Tagged_140B9D780* p)
{
    Tagged_140B9D780 t = {};
    _InterlockedCompareExchange128((long long volatile*)p, 0, 0, (long long*)&t);
    return t;
}

struct alignas(16) Node_140B9D780
{
    Tagged_140B9D780 tNext;                 // 0x00
    char aValue[sizeof(Value_140B9D780)];   // 0x10
    Value_140B9D780* Value() { return (Value_140B9D780*)aValue; }
};

struct Pool140B90240;
void sub_0000000140B90240(Pool140B90240* pThis);   // 0x0000000140B90240

struct Node_140B915F0;
struct Head_140B915F0;
void sub_0000000140B915F0(Head_140B915F0* pHead, Node_140B915F0* pNode);   // 0x0000000140B915F0

struct Queue_140B9D780
{
    alignas(16) Tagged_140B9D780 tTail;     // 0x00
    alignas(16) Tagged_140B9D780 tHead;     // 0x10
    char unk0x20[0x10];
    char tFree[0x10];                       // 0x30

    bool sub_0000000140B9D780(Value_140B9D780* pOut);   // 0x0000000140B9D780
    void Destroy();
};

// Destroys the queue: pops and drops every value, gives the dummy node back to the free list, then destroys the node pool.
// 0x0000000140B9D620
void Queue_140B9D780::Destroy()
{
    {
        Value_140B9D780 tValue;
        while (sub_0000000140B9D780(&tValue))
            ;
    }
    Node_140B9D780* pDummy = Load_140B9D780(&tHead).pNode;
    pDummy->Value()->~Value_140B9D780();
    if (pDummy)
        sub_0000000140B915F0((Head_140B915F0*)tFree, (Node_140B915F0*)pDummy);
    sub_0000000140B90240((Pool140B90240*)unk0x20);
}
