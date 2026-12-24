// Pops the front value of a lock-free FIFO (Michael-Scott queue with tagged head and tail and a dummy node): copies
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

struct String_140B9E5D0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10
    char aLocal[16];                        // 0x18

    String_140B9E5D0& operator=(const String_140B9E5D0& tOther)
    {
        ((String_1400357E0*)this)->assign(tOther.pData, tOther.nSize);
        return *this;
    }
    ~String_140B9E5D0()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};
// What the queue holds.
struct Value_140B9E5D0
{
    int nKind;                              // 0x00
    alignas(8) int nCode;                              // 0x08
    String_140B9E5D0 sText;                 // 0x10
};

struct Node_140B9E5D0;

struct Tagged_140B9E5D0
{
    Node_140B9E5D0* pNode;                  // 0x00
    long long nTag;                         // 0x08

    bool operator==(const Tagged_140B9E5D0& t) const { return nTag == t.nTag && pNode == t.pNode; }
};

inline Tagged_140B9E5D0 Load_140B9E5D0(Tagged_140B9E5D0* p)
{
    Tagged_140B9E5D0 t = {};
    _InterlockedCompareExchange128((long long volatile*)p, 0, 0, (long long*)&t);
    return t;
}

struct alignas(16) Node_140B9E5D0
{
    Tagged_140B9E5D0 tNext;                 // 0x00
    char aValue[sizeof(Value_140B9E5D0)];   // 0x10
    Value_140B9E5D0* Value() { return (Value_140B9E5D0*)aValue; }
};

struct Node_140B915F0;
struct Head_140B915F0;
void sub_0000000140B915F0(Head_140B915F0* pHead, Node_140B915F0* pNode);   // 0x0000000140B915F0

struct Queue_140B9E5D0
{
    alignas(16) Tagged_140B9E5D0 tTail;     // 0x00
    alignas(16) Tagged_140B9E5D0 tHead;     // 0x10
    char unk0x20[0x10];
    char tFree[0x10];                       // 0x30

    bool sub_0000000140B9E5D0(Value_140B9E5D0* pOut);
};

// 0x0000000140B9E5D0
bool Queue_140B9E5D0::sub_0000000140B9E5D0(Value_140B9E5D0* pOut)
{
    for (;;)
    {
        alignas(16) Tagged_140B9E5D0 tHead = Load_140B9E5D0(&this->tHead);
        alignas(16) Tagged_140B9E5D0 tTail = Load_140B9E5D0(&this->tTail);
        Tagged_140B9E5D0 tNext = Load_140B9E5D0(&tHead.pNode->tNext);
        if (tHead == Load_140B9E5D0(&this->tHead))
        {
            if (tHead.pNode == tTail.pNode)
            {
                if (!tNext.pNode)
                    return false;
                _InterlockedCompareExchange128((long long volatile*)&this->tTail, tTail.nTag + 1, (long long)tNext.pNode, (long long*)&tTail);
            }
            else
            {
                *pOut = *tNext.pNode->Value();
                if (_InterlockedCompareExchange128((long long volatile*)&this->tHead, tHead.nTag + 1, (long long)tNext.pNode, (long long*)&tHead))
                {
                    Node_140B9E5D0* pOld = tHead.pNode;
                    pOld->Value()->~Value_140B9E5D0();
                    if (pOld)
                        sub_0000000140B915F0((Head_140B915F0*)tFree, (Node_140B915F0*)pOld);
                    return true;
                }
            }
        }
    }
}
