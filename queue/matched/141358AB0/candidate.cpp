struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

extern const char g_000000014171B7B8[];   // 0x000000014171B7B8
extern const char g_000000014167F0C8[];   // 0x000000014167F0C8
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct String_141358AB0
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    long long nCapacity;            // 0x10, top bit set: inline storage

    ~String_141358AB0()
    {
        if (nCapacity >= 0)
        {
            void* p = pData;
            sub_0000000140B3AC60()->Free(p);
        }
    }
};

struct Base_141358AB0
{
    const void* pVtbl;
    ~Base_141358AB0() { pVtbl = g_000000014167F0C8; }
};

struct Object_141358AB0 : Base_141358AB0
{
    String_141358AB0 tName;                 // 0x08
    ~Object_141358AB0() { pVtbl = g_000000014171B7B8; }
};

// Destructor body: frees the name string's heap storage, then resets the vtable to the base's.
// 0x0000000141358AB0
void sub_0000000141358AB0(Object_141358AB0* pObject)
{
    pObject->~Object_141358AB0();
}
