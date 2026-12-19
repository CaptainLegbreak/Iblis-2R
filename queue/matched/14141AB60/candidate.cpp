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

extern const char g_000000014180CFE8[];   // 0x000000014180CFE8
extern const char g_000000014176C5F0[];   // 0x000000014176C5F0
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct String_14141AB60
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    long long nCapacity;            // 0x10, top bit set: inline storage

    ~String_14141AB60()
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

struct Base_14141AB60
{
    const void* pVtbl;
    ~Base_14141AB60() { pVtbl = g_000000014176C5F0; }
};

struct Object_14141AB60 : Base_14141AB60
{
    String_14141AB60 tName;            // 0x08
    char aUnk20[0x18];          // 0x20
    Array_140746DE0 tMember;        // 0x38
    ~Object_14141AB60() { pVtbl = g_000000014180CFE8; }
};

// Scalar deleting destructor (compiler-made in the original): destroys the member and the name string,
// resets the vtable to the base's, then frees the object when bit 0 is set.
// 0x000000014141AB60
Object_14141AB60* sub_000000014141AB60(Object_14141AB60* pObject, unsigned int nFlags)
{
    pObject->~Object_14141AB60();
    if (nFlags & 1)
        GetAllocator()->Free(pObject);
    return pObject;
}
