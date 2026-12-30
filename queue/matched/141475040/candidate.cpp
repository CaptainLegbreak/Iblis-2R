// iblis: std:c++17
struct IAllocator_415AEB00;
struct IAllocator_415AEB00VTable
{
    void (*pReserved[4])();
    void (*pfFree)(IAllocator_415AEB00*, void*);           // +0x20
};
struct IAllocator_415AEB00
{
    const IAllocator_415AEB00VTable* pVTable;
};
IAllocator_415AEB00* FOG_GetAllocator();   // 0x0000000140B3AC60

extern "C" unsigned long long strlen(const char* sz);
#pragma intrinsic(strlen)
__forceinline unsigned long long Length(const char* sz) { return *sz ? strlen(sz) : 0; }
struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0
struct String_1400357E0
{
    char* pData;                                // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;           // the top bit: the characters are in the local buffer
    char aBuffer[16];                           // 0x18

    // For a text that a function fills in.
    struct Later {};
    __forceinline explicit String_1400357E0(Later) {}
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
            pAllocator->pVTable->pfFree(pAllocator, pAllocation);
        }
    }
    __forceinline String_1400357E0(const char* pText, unsigned long long nLength) { sub_000000014005CDB0(this, pText, nLength); }
    __forceinline String_1400357E0(const char* sz) { sub_000000014005CDB0(this, sz, Length(sz)); }
    __forceinline String_1400357E0(const String_1400357E0& t) { sub_000000014005CDB0(this, t.pData, t.nSize); }
    __forceinline String_1400357E0(String_1400357E0&& other)
    {
        if (!other.bNotOwned)
        {
            pData = other.pData;
            bNotOwned = 0;
            nSize = other.nSize;
            nCapacity = other.nCapacity;
            other.pData = other.aBuffer;
            other.nSize = 0;
            other.nCapacity = 15;
            other.bNotOwned = 1;
            other.pData[0] = 0;
        }
        else
            sub_000000014005CDB0(this, other.pData, other.nSize);
    }
    String_1400357E0& append(const char* pText, unsigned long long nLength);   // 0x000000014005EEE0
};
struct Record_14145F690;
Record_14145F690* sub_000000014145F690(Record_14145F690* pThis, const Record_14145F690* pOther);   // 0x000000014145F690
struct Tree_140510DA0;
Tree_140510DA0* sub_000000014145F540(Tree_140510DA0* pThis, const Tree_140510DA0* pOther);   // 0x000000014145F540
struct Tree;
void sub_00000001400E8000(Tree* pTree);   // 0x00000001400E8000
struct Node_141451550;
void sub_0000000141451550(void* pTree, Node_141451550* pNode);   // 0x0000000141451550
struct NodeBase
{
    NodeBase* pParent;                          // 0x00
    NodeBase* pLeft;                            // 0x08
    NodeBase* pRight;                           // 0x10
    unsigned char nColor;                       // 0x18
};
// The next node in order.
__forceinline const NodeBase* Next(const NodeBase* p)
{
    if (p->pRight)
    {
        p = p->pRight;
        while (p->pLeft)
            p = p->pLeft;
    }
    else
    {
        const NodeBase* pUp = p->pParent;
        while (p == pUp->pRight)
        {
            p = pUp;
            pUp = pUp->pParent;
        }
        if (p->pRight != pUp)
            p = pUp;
    }
    return p;
}
template <class T>
struct Map
{
    struct Node : NodeBase { T t; };            // 0x20
    struct Iterator
    {
        const NodeBase* p;

        __forceinline const T& operator*() const { return static_cast<const Node*>(p)->t; }
        __forceinline Iterator& operator++() { p = Next(p); return *this; }
        __forceinline bool operator!=(const Iterator& t) const { return p != t.p; }
    };
    NodeBase tEnd;                              // 0x00  its parent is the root, its left the first
    unsigned long long nCount;                  // 0x20

    __forceinline Iterator begin() const { return Iterator{ tEnd.pLeft }; }
    __forceinline Iterator end() const { return Iterator{ &tEnd }; }
};
// How many calls ended in which way.
struct Codes
{
    void* apData[5];                            // 0x00

    __forceinline Codes(const Codes& t) { sub_000000014145F540(reinterpret_cast<Tree_140510DA0*>(this), reinterpret_cast<const Tree_140510DA0*>(&t)); }
    __forceinline ~Codes() { sub_00000001400E8000(reinterpret_cast<Tree*>(this)); }
};
struct Stats
{
    unsigned long long n00;                     // 0x00
    unsigned long long n08;                     // 0x08
    unsigned long long n10;                     // 0x10
    unsigned long long n18;                     // 0x18
    double f20;                                 // 0x20
    Codes tCodes;                               // 0x28
    unsigned long long n50;                     // 0x50
    unsigned long long n58;                     // 0x58
    unsigned long long n60;                     // 0x60
    unsigned long long n68;                     // 0x68
    unsigned long long n70;                     // 0x70
    unsigned long long n78;                     // 0x78
    unsigned long long n80;                     // 0x80
};
struct Entry
{
    String_1400357E0 tName;                     // 0x00
    Stats tStats;                               // 0x28
};
struct Entries : Map<Entry>
{
    __forceinline ~Entries() { sub_0000000141451550(this, reinterpret_cast<Node_141451550*>(tEnd.pParent)); }
};
struct Group
{
    String_1400357E0 tName;                     // 0x00
    Entries tEntries;                           // 0x28

    __forceinline Group(const Group& t) : tName(String_1400357E0::Later()) { sub_000000014145F690(reinterpret_cast<Record_14145F690*>(this), reinterpret_cast<const Record_14145F690*>(&t)); }
};
struct Report
{
    virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Slot4(); virtual void Slot5();
    virtual void Slot6(); virtual void Slot7(); virtual void Slot8(); virtual void Slot9(); virtual void Slot10(); virtual void Slot11();
    virtual void Slot12(); virtual void Slot13(); virtual void Slot14(); virtual void Slot15(); virtual void Slot16();
    virtual const Map<Group>& GetGroups();
};
struct Sender_141475040
{
    void sub_0000000141474AA0(const String_1400357E0& tGroup, const String_1400357E0& tName, const Stats& tStats);   // 0x0000000141474AA0
    void sub_0000000141475040(Report& tReport);
};
// Sends every entry of every group.
// 0x0000000141475040
void Sender_141475040::sub_0000000141475040(Report& tReport)
{
    for (Group tGroup : tReport.GetGroups())
        for (Entry tEntry : tGroup.tEntries)
            sub_0000000141474AA0(tGroup.tName, tEntry.tName, tEntry.tStats);
}
