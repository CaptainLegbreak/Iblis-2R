// iblis: std:c++17
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* FOG_GetAllocator();   // 0x0000000140B3AC60

struct String_1400357E0
{
    char* pData;                                // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;           // the top bit: the characters are in the local buffer
    char aBuffer[16];                           // 0x18

    __forceinline String_1400357E0() : nSize(0)
    {
        pData = aBuffer;
        nCapacity = 15;
        bNotOwned = 1;
        *pData = 0;
    }
    __forceinline ~String_1400357E0()
    {
        if (!bNotOwned)
        {
            void* const pAllocation = pData;
            IAllocator_415AEB00* const pAllocator = FOG_GetAllocator();
            pAllocator->Free(pAllocation);
        }
    }
    String_1400357E0(const char* pText, unsigned long long nLength);   // 0x000000014005CDB0
    void reserve(unsigned long long nRequired);   // 0x000000014005CEA0
    String_1400357E0& append(const char* pText, unsigned long long nLength);   // 0x000000014005EEE0
    String_1400357E0& assign(const char* pText, unsigned long long nLength);   // 0x00000001400648B0
    __forceinline char* end() { return pData + nSize; }
    __forceinline void push_back(char c)
    {
        const unsigned long long nNew = nSize + 1;
        reserve(nNew);
        *end() = c;
        pData[nNew] = 0;
        nSize = nNew;
    }
};

// The same text, with its constructor from one that goes away.
struct String_000000014005D040 : String_1400357E0
{
    __forceinline String_000000014005D040(const String_1400357E0& t) : String_1400357E0(t.pData, t.nSize) {}
    String_000000014005D040(String_000000014005D040&& other);   // 0x000000014005D040
};
struct NoValue {};
struct Value_1414731F0
{
    __forceinline explicit Value_1414731F0(NoValue) {}
    unsigned long long n;

    Value_1414731F0();
    Value_1414731F0(const Value_1414731F0& t) = default;
};
struct Metric_1414731F0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual Value_1414731F0 GetValue();
};
template <class T> struct Node_1414731F0
{
    Node_1414731F0* pParent;                    // 0x00
    Node_1414731F0* pLeft;                      // 0x08
    Node_1414731F0* pRight;                     // 0x10
    bool bBlack;                                // 0x18
    T tEntry;                                   // 0x20
};
template <class T> __forceinline Node_1414731F0<T>* Next(Node_1414731F0<T>* x)
{
    if (x->pRight)
    {
        x = x->pRight;
        while (x->pLeft)
            x = x->pLeft;
        return x;
    }
    Node_1414731F0<T>* y = x->pParent;
    while (x == y->pRight)
    {
        x = y;
        y = y->pParent;
    }
    if (x->pRight != y)
        x = y;
    return x;
}
template <class T> struct Iterator_1414731F0
{
    Node_1414731F0<T>* pNode;

    __forceinline bool operator!=(const Iterator_1414731F0& t) const { return pNode != t.pNode; }
    __forceinline T& operator*() const { return pNode->tEntry; }
    __forceinline Iterator_1414731F0& operator++() { pNode = Next(pNode); return *this; }
};
// A sorted tree whose end is the tree itself.
template <class T> struct Tree_1414731F0
{
    typedef Node_1414731F0<T> Node;
    Node* pRoot;                                // 0x00
    Node* pFirst;                               // 0x08
    Node* pLast;                                // 0x10
    bool bBlack;                                // 0x18
    unsigned long long nCount;                  // 0x20

    __forceinline Tree_1414731F0() : pRoot(nullptr), pFirst(End()), pLast(End()), bBlack(false), nCount(0) {}
    Tree_1414731F0(const Tree_1414731F0& t);
    __forceinline Node* End() const { return reinterpret_cast<Node*>(const_cast<Tree_1414731F0*>(this)); }
    __forceinline Iterator_1414731F0<T> begin() const { return { pFirst }; }
    __forceinline Iterator_1414731F0<T> end() const { return { End() }; }
};
// A metric by its name and its text.
struct Metric_Entry
{
    String_1400357E0 tName;                     // 0x20 in the node
    String_1400357E0 tText;                     // 0x48
    Metric_1414731F0* pMetric;                  // 0x70
};
struct Reading_1414731F0
{
    String_000000014005D040 tName;              // 0x00
    String_000000014005D040 tText;              // 0x28
    Value_1414731F0 tValue;                     // 0x50

    __forceinline Reading_1414731F0(const String_1400357E0& a, const String_1400357E0& b, const Value_1414731F0& v) : tName(a), tText(b), tValue(v) {}
    // Takes the texts; Link stores the value.
    __forceinline Reading_1414731F0(Reading_1414731F0&& t) : tName(static_cast<String_000000014005D040&&>(t.tName)), tText(static_cast<String_000000014005D040&&>(t.tText)), tValue(NoValue()) {}
};
typedef Tree_1414731F0<Reading_1414731F0> Readings;
typedef Node_1414731F0<Reading_1414731F0> ReadingNode;
struct Key_141473860;
struct Node_141473860;
struct InsertPos_141473860
{
    Node_141473860* pNode;
    Node_141473860** ppSlot;
};
struct Tree_141473860
{
    InsertPos_141473860 FindInsertPos(const Key_141473860* pKey);   // 0x0000000141473860
};
struct RBNode_1400A60F0;
void sub_00000001400A60F0(RBNode_1400A60F0** ppRoot, RBNode_1400A60F0* pNode);   // 0x00000001400A60F0

__forceinline void Link(Readings& t, ReadingNode* pParent, ReadingNode** ppLink, ReadingNode* pNode, const Reading_1414731F0& tEntry)
{
    pNode->tEntry.tValue = tEntry.tValue;
    ++t.nCount;
    pNode->pParent = pParent;
    pNode->pLeft = nullptr;
    pNode->pRight = nullptr;
    pNode->bBlack = false;
    if (pParent == t.End())
    {
        t.pRoot = pNode;
        t.pFirst = pNode;
        t.pLast = pNode;
    }
    else
    {
        *ppLink = pNode;
        if (pParent == t.pFirst && ppLink == &pParent->pLeft)
            t.pFirst = pNode;
        if (pParent == t.pLast && ppLink == &pParent->pRight)
            t.pLast = pNode;
    }
    sub_00000001400A60F0(reinterpret_cast<RBNode_1400A60F0**>(&t), reinterpret_cast<RBNode_1400A60F0*>(pNode));
}
__forceinline void Insert(Readings& t, Reading_1414731F0&& tEntry)
{
    const InsertPos_141473860 tPos = reinterpret_cast<Tree_141473860&>(t).FindInsertPos(reinterpret_cast<const Key_141473860*>(&tEntry));
    ReadingNode** const ppLink = reinterpret_cast<ReadingNode**>(tPos.ppSlot);
    if (!ppLink)
        return;
    IAllocator_415AEB00* const pAllocator = FOG_GetAllocator();
    ReadingNode* const pNode = static_cast<ReadingNode*>(pAllocator->Allocate(sizeof(ReadingNode), 0x10));
    pNode->tEntry.Reading_1414731F0::Reading_1414731F0(static_cast<Reading_1414731F0&&>(tEntry));
    Link(t, reinterpret_cast<ReadingNode* const&>(tPos.pNode), ppLink, pNode, tEntry);
}

struct _RTL_SRWLOCK_STUB { void* Ptr; };
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(_RTL_SRWLOCK_STUB* SRWLock);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(_RTL_SRWLOCK_STUB* SRWLock);
struct Guard
{
    _RTL_SRWLOCK_STUB* pLock;

    __forceinline explicit Guard(_RTL_SRWLOCK_STUB& t) { AcquireSRWLockExclusive(&t); pLock = &t; }
    __forceinline ~Guard() { ReleaseSRWLockExclusive(pLock); }
};

struct Registry_1414731F0
{
    char a00[0x60];
    Tree_1414731F0<Metric_Entry> tMetrics;      // 0x60
    _RTL_SRWLOCK_STUB tLock;                    // 0x88

    Readings sub_00000001414731F0();
};

// Reads every metric's value under the lock.
// 0x00000001414731F0
Readings Registry_1414731F0::sub_00000001414731F0()
{
    Readings tResult;
    const Guard tGuard(tLock);
    for (Iterator_1414731F0<Metric_Entry> it = tMetrics.begin(); it != tMetrics.end(); ++it)
        Insert(tResult, Reading_1414731F0((*it).tName, (*it).tText, (*it).pMetric->GetValue()));
    return tResult;
}
