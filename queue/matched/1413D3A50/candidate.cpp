struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

extern const char g_00000001418071D0[];   // 0x00000001418071D0
extern const char g_000000014176C5F0[];   // 0x000000014176C5F0
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
struct Array_140724520;
void sub_0000000140724520(Array_140724520* pThis);   // 0x0000000140724520
struct Message_1413D3AC0;

struct String_1413D3A50
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    long long nCapacity;            // 0x10, top bit set: inline storage

    ~String_1413D3A50()
    {
        if (nCapacity >= 0)
        {
            void* p = pData;
            sub_0000000140BB4BD0()->Free(p);
        }
    }
};

struct Member_1413D3A50
{
    char aData[0x20];
    ~Member_1413D3A50() { sub_0000000140724520((Array_140724520*)this); }
};

struct Base_1413D3A50
{
    const void* pVtbl;
    ~Base_1413D3A50() { pVtbl = g_000000014176C5F0; }
};

struct Message_1413D3AC0 : Base_1413D3A50
{
    void SharedDtor();   // 0x00000001413D3AC0
    String_1413D3A50 tName;            // 0x08
    char aUnk20[0x28];                 // 0x20
    Member_1413D3A50 tFirst;           // 0x48
    Member_1413D3A50 tSecond;          // 0x68
    ~Message_1413D3AC0()
    {
        pVtbl = g_00000001418071D0;
        this->SharedDtor();
    }
};

// Destructor body: runs the object's own teardown, destroys the two members, frees the name string's heap storage,
// then resets the vtable to the base's.
// 0x00000001413D3A50
void sub_00000001413D3A50(Message_1413D3AC0* pObject)
{
    pObject->~Message_1413D3AC0();
}
