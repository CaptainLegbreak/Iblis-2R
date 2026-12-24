struct IAllocator_415AEB00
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
extern const char g_000000014169B820[];   // 0x000000014169B820
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141E3F448
struct IAllocator
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
extern IAllocator* g_pAllocator;   // 0x0000000141E3F510

inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_000000014169B820;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

extern const char g_0000000141718C80[];   // 0x0000000141718C80
extern const char g_000000014167F0C8[];   // 0x000000014167F0C8
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
struct Array_1406B4820;
void sub_00000001406B4820(Array_1406B4820* pThis);   // 0x00000001406B4820

struct String_1413359D0
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    long long nCapacity;            // 0x10, top bit set: inline storage

    ~String_1413359D0()
    {
        if (nCapacity >= 0)
        {
            void* p = pData;
            sub_0000000140B3AC60()->Free(p);
        }
    }
};

struct Member38_1413359D0
{
    char aData[0x18];
    ~Member38_1413359D0() { sub_00000001406B4820(reinterpret_cast<Array_1406B4820*>(this)); }
};

struct Base_1413359D0
{
    const void* pVtbl;
    ~Base_1413359D0() { pVtbl = g_000000014167F0C8; }
};

struct Object_1413359D0 : Base_1413359D0
{
    String_1413359D0 tName;            // 0x08
    char aUnk20[0x18];          // 0x20
    Member38_1413359D0 tMember;        // 0x38
    ~Object_1413359D0() { pVtbl = g_0000000141718C80; }
};

// Scalar deleting destructor (compiler-made in the original): destroys the member and the name string,
// resets the vtable to the base's, then frees the object when bit 0 is set.
// 0x00000001413359D0
Object_1413359D0* sub_00000001413359D0(Object_1413359D0* pObject, unsigned int nFlags)
{
    pObject->~Object_1413359D0();
    if (nFlags & 1)
        GetAllocator()->Free(pObject);
    return pObject;
}
