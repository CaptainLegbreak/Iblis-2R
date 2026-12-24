struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

extern char g_00000001416A0D28[];   // 0x00000001416A0D28
extern const char g_000000014167F0C8[];   // 0x000000014167F0C8
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
struct Array_1406D70E0
{
    ~Array_1406D70E0();   // 0x00000001406D70E0
};
struct Array_1406B4820;
void sub_00000001406B4820(Array_1406B4820* pThis);   // 0x00000001406B4820

struct String_141333AF0
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    long long nCapacity;            // 0x10, top bit set: inline storage

    ~String_141333AF0()
    {
        if (nCapacity >= 0)
        {
            void* p = pData;
            sub_0000000140B3AC60()->Free(p);
        }
    }
};

struct Member38_141333AF0
{
    char aData[0x18];
    ~Member38_141333AF0() { ((Array_1406D70E0*)this)->~Array_1406D70E0(); }
};

struct Member50_141333AF0
{
    char aData[0x18];
    ~Member50_141333AF0() { sub_00000001406B4820((Array_1406B4820*)this); }
};

struct Base_141333AF0
{
    const void* pVtbl;
    ~Base_141333AF0() { pVtbl = g_000000014167F0C8; }
};

struct Object_141333AF0 : Base_141333AF0
{
    String_141333AF0 tName;            // 0x08
    char aUnk20[0x18];          // 0x20
    Member38_141333AF0 tFirst;         // 0x38
    Member50_141333AF0 tSecond;        // 0x50
    ~Object_141333AF0() { pVtbl = g_00000001416A0D28; }
};

// Destructor body: destroys the two members, frees the name string's heap storage, then resets the vtable to the base's.
// 0x0000000141333AF0
void sub_0000000141333AF0(Object_141333AF0* pObject)
{
    pObject->~Object_141333AF0();
}
