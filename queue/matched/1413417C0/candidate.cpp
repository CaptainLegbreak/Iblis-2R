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

extern const char g_00000001417196C0[];   // 0x00000001417196C0
extern const char g_000000014167F0C8[];   // 0x000000014167F0C8
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct String_1413417C0
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    long long nCapacity;            // 0x10, top bit set: inline storage

    ~String_1413417C0()
    {
        if (nCapacity >= 0)
        {
            void* p = pData;
            sub_0000000140B3AC60()->Free(p);
        }
    }
};

struct Array_1406D70E0
{
    char aData[0x18];
    Array_1406D70E0::~Array_1406D70E0();   // 0x00000001406D70E0
};

struct Base_1413417C0
{
    const void* pVtbl;
    ~Base_1413417C0() { pVtbl = g_000000014167F0C8; }
};

struct Object_1413417C0 : Base_1413417C0
{
    String_1413417C0 tName;            // 0x08
    char aUnk20[0x18];          // 0x20
    Array_1406D70E0 tMember;        // 0x38
    ~Object_1413417C0() { pVtbl = g_00000001417196C0; }
};

// Scalar deleting destructor (compiler-made in the original): destroys the member and the name string,
// resets the vtable to the base's, then frees the object when bit 0 is set.
// 0x00000001413417C0
Object_1413417C0* sub_00000001413417C0(Object_1413417C0* pObject, unsigned int nFlags)
{
    pObject->~Object_1413417C0();
    if (nFlags & 1)
        GetAllocator()->Free(pObject);
    return pObject;
}
