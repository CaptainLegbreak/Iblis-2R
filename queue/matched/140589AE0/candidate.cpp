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
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Array_14058A1D0;
void sub_000000014058A1D0(Array_14058A1D0* pThis);   // 0x000000014058A1D0
void sub_00000001404B75E0(void** p);   // 0x00000001404B75E0
void sub_0000000140B4DDE0(void* pList, char* pObject);   // 0x0000000140B4DDE0
extern _RTL_SRWLOCK g_0000000141D37938;   // 0x0000000141D37938
struct sub_0000000140B4D810_Object;
extern sub_0000000140B4D810_Object g_0000000141D378A0;   // 0x0000000141D378A0

struct Link_140589AE0
{
    Link_140589AE0* pNext;                      // 0x00
    Link_140589AE0* pPrev;                      // 0x08
    void Unlink() { pPrev = nullptr; pNext = nullptr; }
    void Reset() { pPrev = this; pNext = this; }
};

// An intrusive list: clearing it unlinks every member.
struct List_140589AE0
{
    Link_140589AE0 tHead;                       // 0x00

    Link_140589AE0* End() { return &tHead; }
    void Clear()
    {
        Link_140589AE0* pLink = tHead.pNext;
        while (pLink != &tHead)
        {
            Link_140589AE0* pNext = pLink->pNext;
            pLink->pPrev = nullptr;
            pLink->pNext = nullptr;
            pLink = pNext;
        }
        tHead.pPrev = &tHead;
        tHead.pNext = &tHead;
    }
    ~List_140589AE0()
    {
        Clear();
        tHead.pPrev = nullptr;
        tHead.pNext = nullptr;
    }
};

struct Vector_140589AE0
{
    void*** pData;                              // 0x00
    long long nSize;                            // 0x08
    long long nCapacity;                        // 0x10, negative: the storage is not owned

    ~Vector_140589AE0()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
            pData = nullptr;
        }
    }
};

struct Entries_140589AE0
{
    char aData[0x18];
    ~Entries_140589AE0() { sub_000000014058A1D0((Array_14058A1D0*)this); }
};

struct Object_140589AE0
{
    char aUnk00[8];
    Entries_140589AE0 tEntries;                 // 0x08
    Vector_140589AE0 tItems;                    // 0x20
    List_140589AE0 tFirst;                      // 0x38
    List_140589AE0 tSecond;                     // 0x48
};

inline void FreeItems(Object_140589AE0* pObject)
{
    if (!pObject)
        return;
    void*** pEnd = pObject->tItems.pData + pObject->tItems.nSize;
    for (void*** ppItem = pObject->tItems.pData; ppItem != pEnd; ++ppItem)
    {
        if (*ppItem)
        {
            sub_00000001404B75E0(*ppItem);
            *ppItem = nullptr;
        }
    }
}

// Frees the object's items, unlinks its two lists, destroys it and gives it back to its pool.
// 0x0000000140589AE0
void sub_0000000140589AE0(Object_140589AE0* pObject)
{
    FreeItems(pObject);
    pObject->tFirst.Clear();
    pObject->tSecond.Clear();
    pObject->~Object_140589AE0();
    AcquireSRWLockExclusive(&g_0000000141D37938);
    sub_0000000140B4DDE0(&g_0000000141D378A0, (char*)pObject);
    ReleaseSRWLockExclusive(&g_0000000141D37938);
}
