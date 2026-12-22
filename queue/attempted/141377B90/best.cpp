// 0x0000000141377B90  scalar deleting destructor of an object holding a map at +0x10, two shared pointers at
// +0x30/+0x40 and a table at +0x50: destroys them in reverse order and frees the object when bit 0 of the flags is
// set. Written as a plain function, like the verified 0x140FF1FB0.
extern "C" long _InterlockedDecrement(long volatile* pAddend);
#pragma intrinsic(_InterlockedDecrement)

struct IAllocator
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct DefaultAllocator
{
    const void* pVtbl;
};
extern const char g_0000000141788AB8[];   // 0x0000000141788AB8
extern DefaultAllocator g_0000000141F2E6B8;   // 0x0000000141F2E6B8
extern IAllocator* g_0000000141F2E780;   // 0x0000000141F2E780

inline IAllocator* GetAllocator()
{
    if (!g_0000000141F2E780)
    {
        g_0000000141F2E6B8.pVtbl = g_0000000141788AB8;
        g_0000000141F2E780 = reinterpret_cast<IAllocator*>(&g_0000000141F2E6B8);
    }
    return g_0000000141F2E780;
}

struct Map_141378A90;
void sub_0000000141378A90(Map_141378A90* pMap);   // 0x0000000141378A90
struct Table_141351E60;
void sub_0000000141351E60(Table_141351E60* pThis);   // 0x0000000141351E60

// std::shared_ptr's control block: uses at +8, weak references at +0xC.
struct RefCount_141377B90
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();                 // +0x10
    virtual void DeleteThis();              // +0x18
    volatile long nUses;                    // 0x08
    volatile long nWeaks;                   // 0x0C

    void Decwref()
    {
        if (_InterlockedDecrement(&nWeaks) == 0)
            DeleteThis();
    }
    void Decref()
    {
        if (_InterlockedDecrement(&nUses) == 0)
        {
            Destroy();
            Decwref();
        }
    }
};

struct SharedPtr_141377B90
{
    void* pObject;
    RefCount_141377B90* pRep;

    ~SharedPtr_141377B90()
    {
        if (pRep)
            pRep->Decref();
    }
};

struct Object_141377B90
{
    char aUnk00[0x10];
    char tMap[0x20];                        // 0x10
    SharedPtr_141377B90 tFirst;             // 0x30
    SharedPtr_141377B90 tSecond;            // 0x40
    char tTable[0x10];                      // 0x50
};

// 0x0000000141377B90
Object_141377B90* sub_0000000141377B90(Object_141377B90* pThis, unsigned int nFlags)
{
    sub_0000000141351E60((Table_141351E60*)pThis->tTable);
    pThis->tSecond.~SharedPtr_141377B90();
    pThis->tFirst.~SharedPtr_141377B90();
    sub_0000000141378A90((Map_141378A90*)pThis->tMap);
    if (nFlags & 1)
        GetAllocator()->Free(pThis);
    return pThis;
}
