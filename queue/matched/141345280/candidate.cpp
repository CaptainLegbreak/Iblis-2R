struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

extern const char g_000000014171A088[];   // 0x000000014171A088
extern const char g_000000014167F0C8[];   // 0x000000014167F0C8
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
struct Array_1406B4820;
void sub_00000001406B4820(Array_1406B4820* pThis);   // 0x00000001406B4820
struct Message_1413452F0;

struct String_141345280
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    long long nCapacity;            // 0x10, top bit set: inline storage

    ~String_141345280()
    {
        if (nCapacity >= 0)
        {
            void* p = pData;
            sub_0000000140B3AC60()->Free(p);
        }
    }
};

struct Member_141345280
{
    char aData[0x20];
    ~Member_141345280() { sub_00000001406B4820((Array_1406B4820*)this); }
};

struct Base_141345280
{
    const void* pVtbl;
    ~Base_141345280() { pVtbl = g_000000014167F0C8; }
};

struct Message_1413452F0 : Base_141345280
{
    void SharedDtor();   // 0x00000001413452F0
    String_141345280 tName;            // 0x08
    char aUnk20[0x28];                 // 0x20
    Member_141345280 tFirst;           // 0x48
    Member_141345280 tSecond;          // 0x68
    ~Message_1413452F0()
    {
        pVtbl = g_000000014171A088;
        this->SharedDtor();
    }
};

// Destructor body: runs the object's own teardown, destroys the two members, frees the name string's heap storage,
// then resets the vtable to the base's.
// 0x0000000141345280
void sub_0000000141345280(Message_1413452F0* pObject)
{
    pObject->~Message_1413452F0();
}
