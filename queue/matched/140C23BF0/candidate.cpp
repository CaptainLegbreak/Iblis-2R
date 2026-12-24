// Ported by tools/clone_port.py from the verified 0x0000000140C23780 (sub_0000000140C23780): the same code once relocations are masked.
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

struct List_140C23E40;
void sub_0000000140C23E40(List_140C23E40* pList);   // 0x0000000140C23E40

// A string that owns its buffer unless its capacity is negative.
struct String_140C23780
{
    char* pData;                        // 0x00
    unsigned long long nSize;           // 0x08
    long long nCapacity;                // 0x10

    ~String_140C23780()
    {
        if (nCapacity >= 0)
        {
            char* p = pData;
            sub_0000000140B3AC60()->Free(p);
        }
    }
};

struct Node_140C23780
{
    Node_140C23780* pNext;              // 0x00
    String_140C23780 tKey;              // 0x08
};

struct Table_140C23780
{
    unsigned long long nBuckets;        // 0x00
    Node_140C23780** ppBuckets;         // 0x08
    unsigned long long nCount;          // 0x10

    void Clear()
    {
        if (ppBuckets)
        {
            for (unsigned long long i = 0; i < nBuckets; ++i)
            {
                Node_140C23780* pNode = ppBuckets[i];
                while (pNode)
                {
                    Node_140C23780* pNext = pNode->pNext;
                    pNode->~Node_140C23780();
                    sub_0000000140B3AC60()->Free(pNode);
                    pNode = pNext;
                }
                ppBuckets[i] = nullptr;
            }
        }
        nCount = 0;
    }
};

extern _RTL_SRWLOCK g_0000000141C33448;   // 0x0000000141C33448
extern char g_0000000141C33450[];   // 0x0000000141C33450
extern List_140C23E40 g_0000000141C33470;   // 0x0000000141C33470

// Under the registry lock, empties its string table and its list.
// 0x0000000140C23BF0
void sub_0000000140C23BF0()
{
    AcquireSRWLockExclusive(&g_0000000141C33448);
    reinterpret_cast<Table_140C23780*>(g_0000000141C33450)->Clear();
    sub_0000000140C23E40(&g_0000000141C33470);
    ReleaseSRWLockExclusive(&g_0000000141C33448);
}
