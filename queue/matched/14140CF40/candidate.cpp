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

extern const char g_000000014180BDB8[];   // 0x000000014180BDB8
extern const char g_000000014176C5F0[];   // 0x000000014176C5F0
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
struct Array_140724520;
void sub_0000000140724520(Array_140724520* pThis);   // 0x0000000140724520

struct String_14140CF40
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    long long nCapacity;            // 0x10, top bit set: inline storage

    ~String_14140CF40()
    {
        if (nCapacity >= 0)
        {
            void* p = pData;
            sub_0000000140BB4BD0()->Free(p);
        }
    }
};

struct Member38_14140CF40
{
    char aData[0x18];
    ~Member38_14140CF40() { sub_0000000140724520(reinterpret_cast<Array_140724520*>(this)); }
};

struct Base_14140CF40
{
    const void* pVtbl;
    ~Base_14140CF40() { pVtbl = g_000000014176C5F0; }
};

struct Object_14140CF40 : Base_14140CF40
{
    String_14140CF40 tName;            // 0x08
    char aUnk20[0x20];          // 0x20
    Member38_14140CF40 tMember;        // 0x40
    ~Object_14140CF40() { pVtbl = g_000000014180BDB8; }
};

// Scalar deleting destructor (compiler-made in the original): destroys the member and the name string,
// resets the vtable to the base's, then frees the object when bit 0 is set.
// 0x000000014140CF40
Object_14140CF40* sub_000000014140CF40(Object_14140CF40* pObject, unsigned int nFlags)
{
    pObject->~Object_14140CF40();
    if (nFlags & 1)
        GetAllocator()->Free(pObject);
    return pObject;
}
