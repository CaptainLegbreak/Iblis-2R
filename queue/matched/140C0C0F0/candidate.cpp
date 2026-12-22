// Pops the front value of a lock-free FIFO (Michael-Scott queue with tagged head and tail and a dummy node): copies
// the value out, swings the head, destroys the value left in the old dummy and returns that node to the free list.
// Returns false when the queue is empty.
extern "C" unsigned char _InterlockedCompareExchange128(long long volatile* pDestination, long long nExchangeHigh, long long nExchangeLow, long long* pComparandResult);
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedCompareExchange128, _InterlockedExchangeAdd)


// The counted reference that the queue holds.
class RefCount_140C0C0F0
{
public:
    virtual void* DeletingDestructor(unsigned int nFlags) = 0;
    virtual void* Slot0() = 0;
    virtual void Destroy() = 0;
    virtual void DeleteThis() = 0;

    long volatile nUses;    // 0x08
    long volatile nWeaks;   // 0x0C
};
struct Handle_14090FB40
{
    void* pObject;                          // 0x00
    void* pControl;                         // 0x08

    Handle_14090FB40& operator=(const Handle_14090FB40& tOther);   // 0x00000001401ADFB0
    ~Handle_14090FB40()
    {
        if (RefCount_140C0C0F0* p = (RefCount_140C0C0F0*)pControl)
        {
            if (_InterlockedExchangeAdd(&p->nUses, -1) == 1)
            {
                p->Destroy();
                long nLeft = _InterlockedExchangeAdd(&p->nWeaks, -1);
                if (nLeft - 1 == 0)
                    p->DeleteThis();
            }
        }
    }
};

struct Node_140C0C0F0;

struct Tagged_140C0C0F0
{
    Node_140C0C0F0* pNode;                  // 0x00
    long long nTag;                         // 0x08

    bool operator==(const Tagged_140C0C0F0& t) const { return nTag == t.nTag && pNode == t.pNode; }
};

inline Tagged_140C0C0F0 Load_140C0C0F0(Tagged_140C0C0F0* p)
{
    Tagged_140C0C0F0 t = {};
    _InterlockedCompareExchange128((long long volatile*)p, 0, 0, (long long*)&t);
    return t;
}

struct alignas(16) Node_140C0C0F0
{
    Tagged_140C0C0F0 tNext;                 // 0x00
    char aValue[0xC0];                      // 0x10
    Handle_14090FB40* Value() { return (Handle_14090FB40*)aValue; }
};

struct Node_140C0C2C0;
struct Head_140C0C2C0;
void sub_0000000140C0C2C0(Head_140C0C2C0* pHead, Node_140C0C2C0* pNode);   // 0x0000000140C0C2C0

struct Queue_140C0C0F0
{
    alignas(16) Tagged_140C0C0F0 tTail;     // 0x00
    alignas(16) Tagged_140C0C0F0 tHead;     // 0x10
    char unk0x20[0x10];
    char tFree[0x10];                       // 0x30

    bool sub_0000000140C0C0F0(Handle_14090FB40* pOut);
};

// 0x0000000140C0C0F0
bool Queue_140C0C0F0::sub_0000000140C0C0F0(Handle_14090FB40* pOut)
{
    for (;;)
    {
        alignas(16) Tagged_140C0C0F0 tHead = Load_140C0C0F0(&this->tHead);
        alignas(16) Tagged_140C0C0F0 tTail = Load_140C0C0F0(&this->tTail);
        Tagged_140C0C0F0 tNext = Load_140C0C0F0(&tHead.pNode->tNext);
        if (tHead == Load_140C0C0F0(&this->tHead))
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
                    tHead.pNode->Value()->~Handle_14090FB40();
                    sub_0000000140C0C2C0((Head_140C0C2C0*)tFree, (Node_140C0C2C0*)tHead.pNode);
                    return true;
                }
            }
        }
    }
}
