struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

extern const char g_0000000141808A68[];   // 0x0000000141808A68
extern const char g_000000014176C5F0[];   // 0x000000014176C5F0
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct String_1413E9310
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    long long nCapacity;            // 0x10, top bit set: inline storage

    ~String_1413E9310()
    {
        if (nCapacity >= 0)
        {
            void* p = pData;
            sub_0000000140BB4BD0()->Free(p);
        }
    }
};

struct Base_1413E9310
{
    const void* pVtbl;
    ~Base_1413E9310() { pVtbl = g_000000014176C5F0; }
};

struct Object_1413E9310 : Base_1413E9310
{
    String_1413E9310 tName;                 // 0x08
    ~Object_1413E9310() { pVtbl = g_0000000141808A68; }
};

// Destructor body: frees the name string's heap storage, then resets the vtable to the base's.
// 0x00000001413E9310
void sub_00000001413E9310(Object_1413E9310* pObject)
{
    pObject->~Object_1413E9310();
}
