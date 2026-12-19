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

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct sub_000000014111EFB0_Obj;
void sub_000000014111EFB0(sub_000000014111EFB0_Obj* pThis);   // 0x000000014111EFB0

struct String_14111FF40
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    long long nCapacity;            // 0x10, negative: inline storage

    ~String_14111FF40()
    {
        if (nCapacity >= 0)
        {
            void* p = pData;
            sub_0000000140BB4BD0()->Free(p);
        }
    }
};
struct Member10_14111FF40
{
    char aData[0xb0];
    ~Member10_14111FF40() { sub_000000014111EFB0(reinterpret_cast<sub_000000014111EFB0_Obj*>(this)); }
};
struct Object_14111FF40
{
    void* p0;                       // 0x00
    void* p8;                       // 0x08
    Member10_14111FF40 tMember;     // 0x10
    String_14111FF40 tName;         // 0xC0
};

// Scalar deleting destructor (compiler-made in the original): frees the name string's heap storage, destroys the
// member at +0x10, then frees the object when bit 0 is set.
// 0x000000014111FF40
Object_14111FF40* sub_000000014111FF40(Object_14111FF40* pThis, unsigned int nFlags)
{
    pThis->~Object_14111FF40();
    if (nFlags & 1)
    {
        IAllocator* pAllocator = GetAllocator();
        if (pThis)
            pAllocator->Free(pThis);
    }
    return pThis;
}
