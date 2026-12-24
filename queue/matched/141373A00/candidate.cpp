// iblis: std:c++17
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
struct Owner_14084BD50;
void sub_000000014084BD50(Owner_14084BD50* pThis);   // 0x000000014084BD50
struct Map_14084BAD0;
void sub_000000014084BAD0(Map_14084BAD0* pMap);   // 0x000000014084BAD0
// iblis: differs the others declare it as void(Table_14084BAD0*), this function needs the members
struct Map_141376330;
void sub_0000000141376330(Map_141376330* pMap);   // 0x0000000141376330
struct Map_141376400;
void sub_0000000141376400(Map_141376400* pMap);   // 0x0000000141376400
struct Map_140545710;
void sub_0000000140545710(Map_140545710* pMap);   // 0x0000000140545710
struct Array_140724520;
void sub_0000000140724520(Array_140724520* pThis);   // 0x0000000140724520
struct D2BucketTable;
void Member_140079D20(D2BucketTable* pTable);   // 0x0000000140085E30
struct Array_140746DE0
{
    char a00[0x18];                         // 0x00

    ~Array_140746DE0();   // 0x0000000140746DE0
};
extern const char g_00000001417FF730[];   // 0x00000001417FF730
extern const char g_00000001418072F0[];   // 0x00000001418072F0
extern const char g_000000014176C5F0[];   // 0x000000014176C5F0
extern const char g_00000001417388B0[];   // 0x00000001417388B0
extern const char g_000000014175CFD0[];   // 0x000000014175CFD0
extern const char g_00000001417743D0[];   // 0x00000001417743D0
// iblis: differs the others declare it as void*[], this function needs the members
extern const char g_000000014178C008[];   // 0x000000014178C008

struct Listener_141373A00;
struct Source_141373A00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Remove(Listener_141373A00* pListener);
};
struct Task_141373A00
{
    virtual void Slot0();
    virtual void Cancel();
};
struct Job_141373A00
{
    char a00[0x48];
    Task_141373A00* pTask;                          // 0x48
};
struct Value_141373A00
{
    char a00[0x28];                         // 0x00
    Job_141373A00* pJob;                            // 0x28

    ~Value_141373A00() { sub_000000014084BD50(reinterpret_cast<Owner_14084BD50*>(this)); }
};
struct Node_141373A00
{
    Node_141373A00* pNext;                          // 0x00
    Value_141373A00 tValue;                         // 0x08
};
struct Iterator_141373A00
{
    Node_141373A00* pNode;                          // 0x00
    Node_141373A00** ppBucket;                      // 0x08
    Node_141373A00** ppEnd;                         // 0x10

    Iterator_141373A00(Node_141373A00* p, Node_141373A00** ppB, Node_141373A00** ppE) : pNode(p), ppBucket(ppB), ppEnd(ppE) {}
    Value_141373A00& operator*() const { return pNode->tValue; }
    bool operator!=(const Iterator_141373A00& t) const { return pNode != t.pNode; }
    Iterator_141373A00& operator++()
    {
        if (pNode)
            pNode = pNode->pNext;
        if (!pNode)
            NextBucket();
        return *this;
    }
    void NextBucket()
    {
        for (++ppBucket; ppBucket < ppEnd; ++ppBucket)
        {
            pNode = *ppBucket;
            if (pNode)
                break;
        }
    }
};
struct Map_141373A00
{
    unsigned long long nBuckets;            // 0x00
    Node_141373A00** ppBuckets;                     // 0x08
    unsigned long long nCount;              // 0x10
    float fMaxLoad;                         // 0x18

    ~Map_141373A00() { sub_000000014084BAD0(reinterpret_cast<Map_14084BAD0*>(this)); }
    Iterator_141373A00 begin() const
    {
        if (ppBuckets)
        {
            Iterator_141373A00 t(*ppBuckets, ppBuckets, ppBuckets + nBuckets);
            if (!t.pNode)
                t.NextBucket();
            return t;
        }
        return end();
    }
    Iterator_141373A00 end() const { return Iterator_141373A00(nullptr, ppBuckets + nBuckets, ppBuckets + nBuckets); }
    void Clear()
    {
        if (ppBuckets)
        {
            for (unsigned long long i = 0; i < nBuckets; ++i)
            {
                Node_141373A00* pNode = ppBuckets[i];
                while (pNode)
                {
                    Node_141373A00* const pNext = pNode->pNext;
                    pNode->tValue.~Value_141373A00();
                    sub_0000000140BB4BD0()->Free(pNode);
                    pNode = pNext;
                }
                ppBuckets[i] = nullptr;
            }
        }
        nCount = 0;
    }
};
struct Array_141373A00
{
    void* pData;                            // 0x00
    unsigned long long nCount;              // 0x08
    long long nCapacity;                    // 0x10  negative: the storage is not owned

    ~Array_141373A00()
    {
        if (nCapacity >= 0)
        {
            void* p = pData;
            sub_0000000140BB4BD0()->Free(p);
            pData = nullptr;
        }
    }
};
struct Text_141373A00
{
    void* pData;                            // 0x00
    unsigned long long nCount;              // 0x08
    long long nCapacity;                    // 0x10  negative: the storage is not owned
    char aBuffer[16];                       // 0x18

    ~Text_141373A00()
    {
        if (nCapacity >= 0)
        {
            void* p = pData;
            sub_0000000140BB4BD0()->Free(p);
        }
    }
};
struct MessageBase_141373A00
{
    const void* pVtbl;                      // 0x00

    ~MessageBase_141373A00() { pVtbl = g_000000014176C5F0; }
};
struct Ints_141373A00
{
    char a00[0x18];                         // 0x00

    ~Ints_141373A00() { sub_0000000140724520(reinterpret_cast<Array_140724520*>(this)); }
};
struct Message_141373A00 : MessageBase_141373A00
{
    Text_141373A00 tUnknown;                        // 0x08
    char a30[8];                            // 0x30
    Ints_141373A00 t38;                             // 0x38
    Array_140746DE0 t50;                    // 0x50

    ~Message_141373A00() { pVtbl = g_00000001418072F0; }
};
struct Table3_141373A00
{
    char a00[0x20];                         // 0x00

    ~Table3_141373A00() { sub_0000000141376400(reinterpret_cast<Map_141376400*>(this)); }
};
struct Table4_141373A00
{
    char a00[0x20];                         // 0x00

    ~Table4_141373A00() { sub_0000000141376330(reinterpret_cast<Map_141376330*>(this)); }
};
struct Table2_141373A00
{
    char a00[0x48];                         // 0x00

    ~Table2_141373A00() { Member_140079D20(reinterpret_cast<D2BucketTable*>(this)); }
};
struct Table1_141373A00
{
    char a00[0x20];                         // 0x00

    ~Table1_141373A00() { sub_0000000140545710(reinterpret_cast<Map_140545710*>(this)); }
};
struct Listener_141373A00
{
    const void* pVtbl;                      // 0x00

    ~Listener_141373A00() { pVtbl = g_000000014175CFD0; }
};
struct Observer_141373A00
{
    const void* pVtbl;                      // 0x00

    ~Observer_141373A00() { pVtbl = g_00000001417388B0; }
};
struct Part_141373A00
{
    const void* pVtbl;                      // 0x00

    ~Part_141373A00() { pVtbl = g_00000001417743D0; }
};
struct Base_141373A00
{
    const void* pVtbl;                      // 0x00

    ~Base_141373A00() { pVtbl = g_000000014178C008; }
};
struct Service_141373A00 : Base_141373A00
{
    void* p08;                              // 0x08
    Source_141373A00* pSource;                      // 0x10
    char a18[0x28];                         // 0x18
    Part_141373A00 tPart;                           // 0x40
    char a48[8];                            // 0x48
    Array_141373A00 t50;                            // 0x50
    Table1_141373A00 t68;                           // 0x68
    Listener_141373A00 tListener;                   // 0x88
    char a90[8];                            // 0x90
    Observer_141373A00 tObserver;                   // 0x98
    char aA0[8];                            // 0xA0
    Table2_141373A00 tA8;                           // 0xA8
    Message_141373A00 tMessage;                     // 0xF0
    Table3_141373A00 t158;                          // 0x158
    Table4_141373A00 t178;                          // 0x178
    char a198[8];                           // 0x198
    Map_141373A00 tJobs;                            // 0x1A0
    char a1C0[0x10];                        // 0x1C0
    Array_141373A00 t1D0;                           // 0x1D0

    ~Service_141373A00();
};

// 0x0000000141373A00
Service_141373A00::~Service_141373A00()
{
    pVtbl = g_00000001417FF730;
    pSource->Remove(&tListener);
    for (Value_141373A00& tValue : tJobs)
    {
        if (tValue.pJob && tValue.pJob->pTask)
            tValue.pJob->pTask->Cancel();
    }
    tJobs.Clear();
}
