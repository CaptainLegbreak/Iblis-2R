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
extern const char g_0000000141788AB8[];   // 0x0000000141788AB8
extern DefaultAllocator g_0000000141F2E6B8;   // 0x0000000141F2E6B8
struct IAllocator
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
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

extern const char g_0000000141806920[];   // 0x0000000141806920
extern const char g_000000014176C5F0[];   // 0x000000014176C5F0
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct String_1413CFF90
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    long long nCapacity;            // 0x10, top bit set: inline storage

    ~String_1413CFF90()
    {
        if (nCapacity >= 0)
        {
            void* p = pData;
            sub_0000000140BB4BD0()->Free(p);
        }
    }
};

struct Array_140746DE0
{
    char aData[0x18];
    Array_140746DE0::~Array_140746DE0();   // 0x0000000140746DE0
};

struct Base_1413CFF90
{
    const void* pVtbl;
    ~Base_1413CFF90() { pVtbl = g_000000014176C5F0; }
};

struct Object_1413CFF90 : Base_1413CFF90
{
    String_1413CFF90 tName;            // 0x08
    char aUnk20[0x18];          // 0x20
    Array_140746DE0 tMember;        // 0x38
    ~Object_1413CFF90() { pVtbl = g_0000000141806920; }
};

// Scalar deleting destructor (compiler-made in the original): destroys the member and the name string,
// resets the vtable to the base's, then frees the object when bit 0 is set.
// 0x00000001413CFF90
Object_1413CFF90* sub_00000001413CFF90(Object_1413CFF90* pObject, unsigned int nFlags)
{
    pObject->~Object_1413CFF90();
    if (nFlags & 1)
        GetAllocator()->Free(pObject);
    return pObject;
}
