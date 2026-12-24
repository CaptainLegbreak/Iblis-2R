struct IAllocator_415AEB00 {virtual void Slot0();virtual void Slot1();virtual void Slot2();virtual void Slot3();virtual void Free(void*);};
IAllocator_415AEB00* sub_0000000140B3AC60(); // 0x0000000140B3AC60

struct Member_14006EFD0
{
    char d[0x20];
    ~Member_14006EFD0(); // 0x0000000140077120
};

// A buffer whose storage is freed on destruction unless the capacity is negative (not owned).
struct Buffer_1412D63E0
{
    void* pData;
    long long nSize;
    long long nCapacity;
    ~Buffer_1412D63E0()
    {
        if (nCapacity >= 0)
        {
            void* p = pData;
            sub_0000000140B3AC60()->Free(p);
        }
    }
};

// The same, clearing the pointer afterwards.
struct ClearedBuffer_1412D63E0
{
    void* pData;
    long long nSize;
    long long nCapacity;
    ~ClearedBuffer_1412D63E0()
    {
        if (nCapacity >= 0)
        {
            void* p = pData;
            sub_0000000140B3AC60()->Free(p);
            pData = 0;
        }
    }
};

struct Object_1412D63E0
{
    char pad0[0x10];
    ClearedBuffer_1412D63E0 tBuffer10;      // 0x10
    char pad28[0x30 - 0x28];
    Member_14006EFD0 tMember30;             // 0x30
    Buffer_1412D63E0 tBuffer50;             // 0x50
    char pad68[0x78 - 0x68];
    Buffer_1412D63E0 tBuffer78;             // 0x78
    char pad90[0xA0 - 0x90];
    Buffer_1412D63E0 tBufferA0;             // 0xA0
    char padB8[0xC8 - 0xB8];
    Buffer_1412D63E0 tBufferC8;             // 0xC8
};

// Destructor body: frees the four buffers from 0xC8 down, destroys the member at 0x30, then frees the buffer at 0x10.
// 0x00000001412D63E0
void sub_00000001412D63E0(Object_1412D63E0* pObject)
{
    pObject->~Object_1412D63E0();
}
