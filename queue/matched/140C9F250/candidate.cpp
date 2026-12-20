struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

struct List_140C9F8A0;
void sub_0000000140C9F8A0(List_140C9F8A0* pList);   // 0x0000000140C9F8A0

// A string that owns its buffer unless its capacity is negative.
struct String_140C9F250
{
    char* pData;                        // 0x00
    unsigned long long nSize;           // 0x08
    long long nCapacity;                // 0x10

    ~String_140C9F250()
    {
        if (nCapacity >= 0)
        {
            char* p = pData;
            sub_0000000140BB4BD0()->Free(p);
        }
    }
};

struct Node_140C9F250
{
    Node_140C9F250* pNext;              // 0x00
    String_140C9F250 tKey;              // 0x08
};

struct Table_140C9F250
{
    unsigned long long nBuckets;        // 0x00
    Node_140C9F250** ppBuckets;         // 0x08
    unsigned long long nCount;          // 0x10

    void Clear()
    {
        if (ppBuckets)
        {
            for (unsigned long long i = 0; i < nBuckets; ++i)
            {
                Node_140C9F250* pNode = ppBuckets[i];
                while (pNode)
                {
                    Node_140C9F250* pNext = pNode->pNext;
                    pNode->~Node_140C9F250();
                    sub_0000000140BB4BD0()->Free(pNode);
                    pNode = pNext;
                }
                ppBuckets[i] = nullptr;
            }
        }
        nCount = 0;
    }
};

extern _RTL_SRWLOCK g_0000000141D22698;   // 0x0000000141D22698
extern char g_0000000141D226A0[];   // 0x0000000141D226A0
extern char g_0000000141D226C0[];   // 0x0000000141D226C0

// Under the registry lock, empties its string table and its list.
// 0x0000000140C9F250
void sub_0000000140C9F250()
{
    AcquireSRWLockExclusive(&g_0000000141D22698);
    reinterpret_cast<Table_140C9F250*>(g_0000000141D226A0)->Clear();
    sub_0000000140C9F8A0(reinterpret_cast<List_140C9F8A0*>(g_0000000141D226C0));
    ReleaseSRWLockExclusive(&g_0000000141D22698);
}
