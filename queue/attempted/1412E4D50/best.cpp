// iblis: std:c++17
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
struct Owner_1407DAC10;
void sub_00000001407DAC10(Owner_1407DAC10* pThis);   // 0x00000001407DAC10
struct Map_1407DA990;
void sub_00000001407DA990(Map_1407DA990* pMap);   // 0x00000001407DA990
// iblis: differs the others declare it as void(Table_1407DA990*), this function needs the members
struct Map_1412E76C0;
void sub_00000001412E76C0(Map_1412E76C0* pMap);   // 0x00000001412E76C0
struct Map_1412E7790;
void sub_00000001412E7790(Map_1412E7790* pMap);   // 0x00000001412E7790
struct Map_1404D6EC0;
void sub_00000001404D6EC0(Map_1404D6EC0* pMap);   // 0x00000001404D6EC0
struct Array_1406B4820;
void sub_00000001406B4820(Array_1406B4820* pThis);   // 0x00000001406B4820
struct D2BucketTable;
void Member_14006EFD0(D2BucketTable* pTable);   // 0x0000000140077120
struct Array_1406D70E0
{
    char a00[0x18];                         // 0x00

    ~Array_1406D70E0();   // 0x00000001406D70E0
};
extern const char g_00000001417125B0[];   // 0x00000001417125B0
extern const char g_000000014171A2C8[];   // 0x000000014171A2C8
extern const char g_000000014167F0C8[];   // 0x000000014167F0C8
extern const char g_000000014164BCD0[];   // 0x000000014164BCD0
extern const char g_0000000141670118[];   // 0x0000000141670118
extern const char g_00000001416872C0[];   // 0x00000001416872C0
// iblis: differs the others declare it as void*[], this function needs the members
extern const char g_000000014169EBE0[];   // 0x000000014169EBE0

struct Listener_1412E4D50;
struct Source_1412E4D50
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Remove(Listener_1412E4D50* pListener);
};
struct Task_1412E4D50
{
    virtual void Slot0();
    virtual void Cancel();
};
struct Job_1412E4D50
{
    char a00[0x48];
    Task_1412E4D50* pTask;                          // 0x48
};
struct Value_1412E4D50
{
    char a00[0x28];                         // 0x00
    Job_1412E4D50* pJob;                            // 0x28

    ~Value_1412E4D50() { sub_00000001407DAC10(reinterpret_cast<Owner_1407DAC10*>(this)); }
};
struct Node_1412E4D50
{
    Node_1412E4D50* pNext;                          // 0x00
    Value_1412E4D50 tValue;                         // 0x08
};
struct Iterator_1412E4D50
{
    Node_1412E4D50* pNode;                          // 0x00
    Node_1412E4D50** ppBucket;                      // 0x08
    Node_1412E4D50** ppEnd;                         // 0x10

    Iterator_1412E4D50(Node_1412E4D50* p, Node_1412E4D50** ppB, Node_1412E4D50** ppE) : pNode(p), ppBucket(ppB), ppEnd(ppE) {}
    Value_1412E4D50& operator*() const { return pNode->tValue; }
    bool operator!=(const Iterator_1412E4D50& t) const { return pNode != t.pNode; }
    Iterator_1412E4D50& operator++()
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
struct Map_1412E4D50
{
    unsigned long long nBuckets;            // 0x00
    Node_1412E4D50** ppBuckets;                     // 0x08
    unsigned long long nCount;              // 0x10
    float fMaxLoad;                         // 0x18

    ~Map_1412E4D50() { sub_00000001407DA990(reinterpret_cast<Map_1407DA990*>(this)); }
    Iterator_1412E4D50 begin() const
    {
        if (ppBuckets)
        {
            Iterator_1412E4D50 t(*ppBuckets, ppBuckets, ppBuckets + nBuckets);
            if (!t.pNode)
                t.NextBucket();
            return t;
        }
        return end();
    }
    Iterator_1412E4D50 end() const { return Iterator_1412E4D50(nullptr, ppBuckets + nBuckets, ppBuckets + nBuckets); }
    void Clear()
    {
        if (ppBuckets)
        {
            for (unsigned long long i = 0; i < nBuckets; ++i)
            {
                Node_1412E4D50* pNode = ppBuckets[i];
                while (pNode)
                {
                    Node_1412E4D50* const pNext = pNode->pNext;
                    pNode->tValue.~Value_1412E4D50();
                    sub_0000000140B3AC60()->Free(pNode);
                    pNode = pNext;
                }
                ppBuckets[i] = nullptr;
            }
        }
        nCount = 0;
    }
};
struct Array_1412E4D50
{
    void* pData;                            // 0x00
    unsigned long long nCount;              // 0x08
    long long nCapacity;                    // 0x10  negative: the storage is not owned

    ~Array_1412E4D50()
    {
        if (nCapacity >= 0)
        {
            void* p = pData;
            sub_0000000140B3AC60()->Free(p);
            pData = nullptr;
        }
    }
};
struct Text_1412E4D50
{
    void* pData;                            // 0x00
    unsigned long long nCount;              // 0x08
    long long nCapacity;                    // 0x10  negative: the storage is not owned
    char aBuffer[16];                       // 0x18

    ~Text_1412E4D50()
    {
        if (nCapacity >= 0)
        {
            void* p = pData;
            sub_0000000140B3AC60()->Free(p);
        }
    }
};
struct MessageBase_1412E4D50
{
    const void* pVtbl;                      // 0x00

    ~MessageBase_1412E4D50() { pVtbl = g_000000014167F0C8; }
};
struct Ints_1412E4D50
{
    char a00[0x18];                         // 0x00

    ~Ints_1412E4D50() { sub_00000001406B4820(reinterpret_cast<Array_1406B4820*>(this)); }
};
struct Message_1412E4D50 : MessageBase_1412E4D50
{
    Text_1412E4D50 tUnknown;                        // 0x08
    char a30[8];                            // 0x30
    Ints_1412E4D50 t38;                             // 0x38
    Array_1406D70E0 t50;                    // 0x50

    ~Message_1412E4D50() { pVtbl = g_000000014171A2C8; }
};
struct Table3_1412E4D50
{
    char a00[0x20];                         // 0x00

    ~Table3_1412E4D50() { sub_00000001412E7790(reinterpret_cast<Map_1412E7790*>(this)); }
};
struct Table4_1412E4D50
{
    char a00[0x20];                         // 0x00

    ~Table4_1412E4D50() { sub_00000001412E76C0(reinterpret_cast<Map_1412E76C0*>(this)); }
};
struct Table2_1412E4D50
{
    char a00[0x48];                         // 0x00

    ~Table2_1412E4D50() { Member_14006EFD0(reinterpret_cast<D2BucketTable*>(this)); }
};
struct Table1_1412E4D50
{
    char a00[0x20];                         // 0x00

    ~Table1_1412E4D50() { sub_00000001404D6EC0(reinterpret_cast<Map_1404D6EC0*>(this)); }
};
struct Listener_1412E4D50
{
    const void* pVtbl;                      // 0x00

    ~Listener_1412E4D50() { pVtbl = g_0000000141670118; }
};
struct Observer_1412E4D50
{
    const void* pVtbl;                      // 0x00

    ~Observer_1412E4D50() { pVtbl = g_000000014164BCD0; }
};
struct Part_1412E4D50
{
    const void* pVtbl;                      // 0x00

    ~Part_1412E4D50() { pVtbl = g_00000001416872C0; }
};
struct Base_1412E4D50
{
    const void* pVtbl;                      // 0x00

    ~Base_1412E4D50() { pVtbl = g_000000014169EBE0; }
};
struct Service_1412E4D50 : Base_1412E4D50
{
    void* p08;                              // 0x08
    Source_1412E4D50* pSource;                      // 0x10
    char a18[0x28];                         // 0x18
    Part_1412E4D50 tPart;                           // 0x40
    char a48[8];                            // 0x48
    Array_1412E4D50 t50;                            // 0x50
    Table1_1412E4D50 t68;                           // 0x68
    Listener_1412E4D50 tListener;                   // 0x88
    char a90[8];                            // 0x90
    Observer_1412E4D50 tObserver;                   // 0x98
    char aA0[8];                            // 0xA0
    Table2_1412E4D50 tA8;                           // 0xA8
    Message_1412E4D50 tMessage;                     // 0xF0
    Table3_1412E4D50 t158;                          // 0x158
    Table4_1412E4D50 t178;                          // 0x178
    char a198[8];                           // 0x198
    Map_1412E4D50 tJobs;                            // 0x1A0
    char a1C0[0x10];                        // 0x1C0
    Array_1412E4D50 t1D0;                           // 0x1D0

    ~Service_1412E4D50();
};

// 0x00000001412E4D50
Service_1412E4D50::~Service_1412E4D50()
{
    pVtbl = g_00000001417125B0;
    pSource->Remove(&tListener);
    for (Value_1412E4D50& tValue : tJobs)
    {
        if (tValue.pJob && tValue.pJob->pTask)
            tValue.pJob->pTask->Cancel();
    }
    tJobs.Clear();
}
