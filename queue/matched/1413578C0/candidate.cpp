struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

extern const char g_000000014171BB78[];   // 0x000000014171BB78
extern const char g_000000014167F0C8[];   // 0x000000014167F0C8
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct String_1413578C0
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    long long nCapacity;            // 0x10, top bit set: inline storage

    ~String_1413578C0()
    {
        if (nCapacity >= 0)
        {
            void* p = pData;
            sub_0000000140B3AC60()->Free(p);
        }
    }
};

struct Base_1413578C0
{
    const void* pVtbl;
    ~Base_1413578C0() { pVtbl = g_000000014167F0C8; }
};

struct Object_1413578C0 : Base_1413578C0
{
    String_1413578C0 tName;                 // 0x08
    ~Object_1413578C0() { pVtbl = g_000000014171BB78; }
};

// Destructor body: frees the name string's heap storage, then resets the vtable to the base's.
// 0x00000001413578C0
void sub_00000001413578C0(Object_1413578C0* pObject)
{
    pObject->~Object_1413578C0();
}
