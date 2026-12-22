#include <atomic>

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

struct String_140035890;
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0
void sub_0000000140069E00(void* pString, const char* pText, unsigned long long nLength);   // 0x0000000140069E00
// iblis: differs it assigns a text of a given length to a string (rdx is the text, r8 its length)
// A string with room for 16 characters inside it.
struct Text_140C12500
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[0x10];                     // 0x18

    Text_140C12500(const char* pText, unsigned long long nLength) { sub_000000014005CDA0((String_140035890*)this, pText, nLength); }
    ~Text_140C12500()
    {
        if (!bNotOwned)
        {
            char* const pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
    void Assign(const Text_140C12500& tOther) { sub_0000000140069E00(this, tOther.pData, tOther.nSize); }
};
struct TextView_140C12500
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
};
struct Key_140C12500
{
    int nKind;                              // 0x00
    TextView_140C12500 tName;                     // 0x08
};
struct Entry_140C12500
{
    int nKind;                              // 0x00
    char aUnknown04[4];
    Text_140C12500 tName;                         // 0x08
    Text_140C12500 tValue;                        // 0x30

    Entry_140C12500(const Key_140C12500& tKey, const TextView_140C12500& tText) : nKind(tKey.nKind), tName(tKey.tName.pData, tKey.tName.nSize), tValue(tText.pData, tText.nSize) {}
    Entry_140C12500& operator=(const Entry_140C12500& tOther)
    {
        nKind = tOther.nKind;
        tName.Assign(tOther.tName);
        tValue.Assign(tOther.tValue);
        return *this;
    }
};

struct Node_140C12500;
struct Tagged_140C12500
{
    Node_140C12500* pNode;                        // 0x00
    long long nTag;                         // 0x08

    bool operator==(const Tagged_140C12500& t) const { return nTag == t.nTag && pNode == t.pNode; }
};

inline Tagged_140C12500 Load(Tagged_140C12500* p)
{
    Tagged_140C12500 t = {};
    _InterlockedCompareExchange128((long long volatile*)p, 0, 0, (long long*)&t);
    return t;
}
inline bool CompareExchange(Tagged_140C12500* p, Node_140C12500* pNode, long long nTag, Tagged_140C12500& tExpected)
{
    return _InterlockedCompareExchange128((long long volatile*)p, nTag, (long long)pNode, (long long*)&tExpected) != 0;
}
inline void Store(Tagged_140C12500* p, Node_140C12500* pNode, long long nTag)
{
    Tagged_140C12500 tOld = *p;
    while (!CompareExchange(p, pNode, nTag, tOld))
    {
    }
}

struct alignas(16) Node_140C12500
{
    Tagged_140C12500 tNext;                       // 0x00
    char aValue[0x60];                      // 0x10

    Entry_140C12500* Value() { return (Entry_140C12500*)aValue; }
};
struct Obj_140C1A7F0;
struct Node_140C1A7F0;
Node_140C1A7F0* sub_0000000140C1A7F0(Obj_140C1A7F0* pObj);   // 0x0000000140C1A7F0

struct Queue_140C12500
{
    alignas(16) Tagged_140C12500 tTail;           // 0x00
    alignas(16) Tagged_140C12500 tHead;           // 0x10
    char aPool[0x10];                       // 0x20

    void Link(Node_140C12500* pNode)
    {
        Store(&pNode->tNext, nullptr, 0);
        for (;;)
        {
            alignas(16) Tagged_140C12500 tTail = Load(&this->tTail);
            alignas(16) Tagged_140C12500 tOldTail = tTail;
            alignas(16) Tagged_140C12500 tNext = Load(&tTail.pNode->tNext);
            alignas(16) Tagged_140C12500 tOldNext = tNext;
            if (tTail == Load(&this->tTail))
            {
                if (!tNext.pNode)
                {
                    if (CompareExchange(&tTail.pNode->tNext, pNode, tNext.nTag + 1, tOldNext))
                    {
                        CompareExchange(&this->tTail, pNode, tTail.nTag + 1, tOldTail);
                        return;
                    }
                }
                else
                {
                    CompareExchange(&this->tTail, tNext.pNode, tTail.nTag + 1, tOldTail);
                }
            }
        }
    }
    void Push(const Entry_140C12500& tEntry)
    {
        Node_140C12500* pNode;
        do
        {
            pNode = (Node_140C12500*)sub_0000000140C1A7F0((Obj_140C1A7F0*)this);
        } while (!pNode);
        *pNode->Value() = tEntry;
        Link(pNode);
    }
};
struct Owner_140C12500
{
    char aUnknown0000[0xB0];
    Queue_140C12500 tEntries;                     // 0x00B0
    char aUnknown00E0[0x6FC8];
    std::atomic<unsigned int> nState;       // 0x70A8

    bool IsClosed() const { return (nState.load(std::memory_order_relaxed) >> 4) & 1; }

    void Queue(const Key_140C12500& tKey, const TextView_140C12500& tText);
};

// Queues a name and a text for the thread that handles them, on a lock-free first-in first-out queue (Michael and
// Scott, with tagged pointers and a dummy node).
// 0x0000000140C12500
void Owner_140C12500::Queue(const Key_140C12500& tKey, const TextView_140C12500& tText)
{
    if (IsClosed())
        return;
    const Entry_140C12500 tEntry(tKey, tText);
    tEntries.Push(tEntry);
}
