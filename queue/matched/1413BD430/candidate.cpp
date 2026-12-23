struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

extern void* g_00000001417FB418[];   // 0x00000001417FB418
extern const char g_000000014176C5F0[];   // 0x000000014176C5F0
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct String_1413BD430
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    long long nCapacity;            // 0x10, top bit set: inline storage

    ~String_1413BD430()
    {
        if (nCapacity >= 0)
        {
            void* p = pData;
            sub_0000000140BB4BD0()->Free(p);
        }
    }
};

struct Base_1413BD430
{
    const void* pVtbl;
    ~Base_1413BD430() { pVtbl = g_000000014176C5F0; }
};

struct Object_1413BD430 : Base_1413BD430
{
    String_1413BD430 tName;                 // 0x08
    ~Object_1413BD430() { pVtbl = (const char*)g_00000001417FB418; }
};

// Destructor body: frees the name string's heap storage, then resets the vtable to the base's.
// 0x00000001413BD430
void sub_00000001413BD430(Object_1413BD430* pObject)
{
    pObject->~Object_1413BD430();
}
