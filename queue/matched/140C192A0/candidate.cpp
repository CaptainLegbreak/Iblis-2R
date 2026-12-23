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
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
struct String_140035890
{
    String_140035890& assign(const char* pText, unsigned long long nLength);   // 0x0000000140069E00
};

struct String_140C192A0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10
    char aLocal[16];                        // 0x18

    String_140C192A0& operator=(const String_140C192A0& tOther)
    {
        ((String_140035890*)this)->assign(tOther.pData, tOther.nSize);
        return *this;
    }
    ~String_140C192A0()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};
// What the queue holds.
struct Value_140C192A0
{
    int nKind;                              // 0x00
    alignas(8) int nCode;                              // 0x08
    String_140C192A0 sText;                 // 0x10
};

struct Node_140C192A0;

struct Tagged_140C192A0
{
    Node_140C192A0* pNode;                  // 0x00
    long long nTag;                         // 0x08

    bool operator==(const Tagged_140C192A0& t) const { return nTag == t.nTag && pNode == t.pNode; }
};

inline Tagged_140C192A0 Load_140C192A0(Tagged_140C192A0* p)
{
    Tagged_140C192A0 t = {};
    _InterlockedCompareExchange128((long long volatile*)p, 0, 0, (long long*)&t);
    return t;
}

struct alignas(16) Node_140C192A0
{
    Tagged_140C192A0 tNext;                 // 0x00
    char aValue[sizeof(Value_140C192A0)];   // 0x10
    Value_140C192A0* Value() { return (Value_140C192A0*)aValue; }
};

struct Node_140C0C2C0;
struct Head_140C0C2C0;
void sub_0000000140C0C2C0(Head_140C0C2C0* pHead, Node_140C0C2C0* pNode);   // 0x0000000140C0C2C0

struct Queue_140C192A0
{
    alignas(16) Tagged_140C192A0 tTail;     // 0x00
    alignas(16) Tagged_140C192A0 tHead;     // 0x10
    char unk0x20[0x10];
    char tFree[0x10];                       // 0x30

    bool sub_0000000140C192A0(Value_140C192A0* pOut);
};

// 0x0000000140C192A0
bool Queue_140C192A0::sub_0000000140C192A0(Value_140C192A0* pOut)
{
    for (;;)
    {
        alignas(16) Tagged_140C192A0 tHead = Load_140C192A0(&this->tHead);
        alignas(16) Tagged_140C192A0 tTail = Load_140C192A0(&this->tTail);
        Tagged_140C192A0 tNext = Load_140C192A0(&tHead.pNode->tNext);
        if (tHead == Load_140C192A0(&this->tHead))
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
                    Node_140C192A0* pOld = tHead.pNode;
                    pOld->Value()->~Value_140C192A0();
                    if (pOld)
                        sub_0000000140C0C2C0((Head_140C0C2C0*)tFree, (Node_140C0C2C0*)pOld);
                    return true;
                }
            }
        }
    }
}
