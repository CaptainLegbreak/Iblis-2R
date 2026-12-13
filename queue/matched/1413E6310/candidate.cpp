struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

extern const char g_00000001418087C8[];   // 0x00000001418087C8
extern const char g_000000014176C5F0[];   // 0x000000014176C5F0
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct String_1413E6310
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    long long nCapacity;            // 0x10, top bit set: inline storage

    ~String_1413E6310()
    {
        if (nCapacity >= 0)
        {
            void* p = pData;
            sub_0000000140BB4BD0()->Free(p);
        }
    }
};

struct Base_1413E6310
{
    const void* pVtbl;
    ~Base_1413E6310() { pVtbl = g_000000014176C5F0; }
};

struct Object_1413E6310 : Base_1413E6310
{
    String_1413E6310 tName;                 // 0x08
    ~Object_1413E6310() { pVtbl = g_00000001418087C8; }
};

// Destructor body: frees the name string's heap storage, then resets the vtable to the base's.
// 0x00000001413E6310
void sub_00000001413E6310(Object_1413E6310* pObject)
{
    pObject->~Object_1413E6310();
}
