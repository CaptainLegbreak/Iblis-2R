struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Array_1405F9000;
void sub_00000001405F9000(Array_1405F9000* pThis);   // 0x00000001405F9000
void sub_0000000140525EB0(void** p);   // 0x0000000140525EB0
void sub_0000000140BC8180(void* pList, char* pObject);   // 0x0000000140BC8180
extern _RTL_SRWLOCK g_0000000141E26BB8;   // 0x0000000141E26BB8
struct sub_0000000140BC7BB0_Object;
extern sub_0000000140BC7BB0_Object g_0000000141E26B20;   // 0x0000000141E26B20

struct Link_1405F8910
{
    Link_1405F8910* pNext;                      // 0x00
    Link_1405F8910* pPrev;                      // 0x08
    void Unlink() { pPrev = nullptr; pNext = nullptr; }
    void Reset() { pPrev = this; pNext = this; }
};

// An intrusive list: clearing it unlinks every member.
struct List_1405F8910
{
    Link_1405F8910 tHead;                       // 0x00

    Link_1405F8910* End() { return &tHead; }
    void Clear()
    {
        Link_1405F8910* pLink = tHead.pNext;
        while (pLink != &tHead)
        {
            Link_1405F8910* pNext = pLink->pNext;
            pLink->pPrev = nullptr;
            pLink->pNext = nullptr;
            pLink = pNext;
        }
        tHead.pPrev = &tHead;
        tHead.pNext = &tHead;
    }
    ~List_1405F8910()
    {
        Clear();
        tHead.pPrev = nullptr;
        tHead.pNext = nullptr;
    }
};

struct Vector_1405F8910
{
    void*** pData;                              // 0x00
    long long nSize;                            // 0x08
    long long nCapacity;                        // 0x10, negative: the storage is not owned

    ~Vector_1405F8910()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
            pData = nullptr;
        }
    }
};

struct Entries_1405F8910
{
    char aData[0x18];
    ~Entries_1405F8910() { sub_00000001405F9000((Array_1405F9000*)this); }
};

struct Object_1405F8910
{
    char aUnk00[8];
    Entries_1405F8910 tEntries;                 // 0x08
    Vector_1405F8910 tItems;                    // 0x20
    List_1405F8910 tFirst;                      // 0x38
    List_1405F8910 tSecond;                     // 0x48
};

inline void FreeItems(Object_1405F8910* pObject)
{
    if (!pObject)
        return;
    void*** pEnd = pObject->tItems.pData + pObject->tItems.nSize;
    for (void*** ppItem = pObject->tItems.pData; ppItem != pEnd; ++ppItem)
    {
        if (*ppItem)
        {
            sub_0000000140525EB0(*ppItem);
            *ppItem = nullptr;
        }
    }
}

// Frees the object's items, unlinks its two lists, destroys it and gives it back to its pool.
// 0x00000001405F8910
void sub_00000001405F8910(Object_1405F8910* pObject)
{
    FreeItems(pObject);
    pObject->tFirst.Clear();
    pObject->tSecond.Clear();
    pObject->~Object_1405F8910();
    AcquireSRWLockExclusive(&g_0000000141E26BB8);
    sub_0000000140BC8180(&g_0000000141E26B20, (char*)pObject);
    ReleaseSRWLockExclusive(&g_0000000141E26BB8);
}
