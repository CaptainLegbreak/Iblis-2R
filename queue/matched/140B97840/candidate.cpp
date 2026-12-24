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
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0
void sub_00000001400648B0(void* pString, const char* pText, unsigned long long nLength);   // 0x00000001400648B0
// iblis: differs it assigns a text of a given length to a string (rdx is the text, r8 its length)
// A string with room for 16 characters inside it.
struct Text_140B97840
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[0x10];                     // 0x18

    Text_140B97840(const char* pText, unsigned long long nLength) { sub_000000014005CDB0((String_1400357E0*)this, pText, nLength); }
    ~Text_140B97840()
    {
        if (!bNotOwned)
        {
            char* const pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
    void Assign(const Text_140B97840& tOther) { sub_00000001400648B0(this, tOther.pData, tOther.nSize); }
};
struct TextView_140B97840
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
};
struct Key_140B97840
{
    int nKind;                              // 0x00
    TextView_140B97840 tName;                     // 0x08
};
struct Entry_140B97840
{
    int nKind;                              // 0x00
    char aUnknown04[4];
    Text_140B97840 tName;                         // 0x08
    Text_140B97840 tValue;                        // 0x30

    Entry_140B97840(const Key_140B97840& tKey, const TextView_140B97840& tText) : nKind(tKey.nKind), tName(tKey.tName.pData, tKey.tName.nSize), tValue(tText.pData, tText.nSize) {}
    Entry_140B97840& operator=(const Entry_140B97840& tOther)
    {
        nKind = tOther.nKind;
        tName.Assign(tOther.tName);
        tValue.Assign(tOther.tValue);
        return *this;
    }
};

struct Node_140B97840;
struct Tagged_140B97840
{
    Node_140B97840* pNode;                        // 0x00
    long long nTag;                         // 0x08

    bool operator==(const Tagged_140B97840& t) const { return nTag == t.nTag && pNode == t.pNode; }
};

inline Tagged_140B97840 Load(Tagged_140B97840* p)
{
    Tagged_140B97840 t = {};
    _InterlockedCompareExchange128((long long volatile*)p, 0, 0, (long long*)&t);
    return t;
}
inline bool CompareExchange(Tagged_140B97840* p, Node_140B97840* pNode, long long nTag, Tagged_140B97840& tExpected)
{
    return _InterlockedCompareExchange128((long long volatile*)p, nTag, (long long)pNode, (long long*)&tExpected) != 0;
}
inline void Store(Tagged_140B97840* p, Node_140B97840* pNode, long long nTag)
{
    Tagged_140B97840 tOld = *p;
    while (!CompareExchange(p, pNode, nTag, tOld))
    {
    }
}

struct alignas(16) Node_140B97840
{
    Tagged_140B97840 tNext;                       // 0x00
    char aValue[0x60];                      // 0x10

    Entry_140B97840* Value() { return (Entry_140B97840*)aValue; }
};
struct Obj_140B9FB20;
struct Node_140B9FB20;
Node_140B9FB20* sub_0000000140B9FB20(Obj_140B9FB20* pObj);   // 0x0000000140B9FB20

struct Queue_140B97840
{
    alignas(16) Tagged_140B97840 tTail;           // 0x00
    alignas(16) Tagged_140B97840 tHead;           // 0x10
    char aPool[0x10];                       // 0x20

    void Link(Node_140B97840* pNode)
    {
        Store(&pNode->tNext, nullptr, 0);
        for (;;)
        {
            alignas(16) Tagged_140B97840 tTail = Load(&this->tTail);
            alignas(16) Tagged_140B97840 tOldTail = tTail;
            alignas(16) Tagged_140B97840 tNext = Load(&tTail.pNode->tNext);
            alignas(16) Tagged_140B97840 tOldNext = tNext;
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
    void Push(const Entry_140B97840& tEntry)
    {
        Node_140B97840* pNode;
        do
        {
            pNode = (Node_140B97840*)sub_0000000140B9FB20((Obj_140B9FB20*)this);
        } while (!pNode);
        *pNode->Value() = tEntry;
        Link(pNode);
    }
};
struct Owner_140B97840
{
    char aUnknown0000[0xB0];
    Queue_140B97840 tEntries;                     // 0x00B0
    char aUnknown00E0[0x6FC8];
    std::atomic<unsigned int> nState;       // 0x70A8

    bool IsClosed() const { return (nState.load(std::memory_order_relaxed) >> 4) & 1; }

    void Queue(const Key_140B97840& tKey, const TextView_140B97840& tText);
};

// Queues a name and a text for the thread that handles them, on a lock-free first-in first-out queue (Michael and
// Scott, with tagged pointers and a dummy node).
// 0x0000000140B97840
void Owner_140B97840::Queue(const Key_140B97840& tKey, const TextView_140B97840& tText)
{
    if (IsClosed())
        return;
    const Entry_140B97840 tEntry(tKey, tText);
    tEntries.Push(tEntry);
}
