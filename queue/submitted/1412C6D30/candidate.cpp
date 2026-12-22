struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

// A buffer freed through the engine allocator unless the capacity is negative (borrowed storage).
struct Buffer_1412C6D30
{
    void* pData;               // 0x00
    long long nSize;           // 0x08
    long long nCapacity;       // 0x10

    ~Buffer_1412C6D30()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0
struct IPayload_1412C6D30
{
    virtual void Destroy(int nFlags);
};
// A callback slot: bit 0 set means a heap pointer, clear means the object lives in the slot.
struct Slot_1412C6D30
{
    unsigned long long nValue;   // 0x00
    char aStorage[0x20];         // 0x08

    ~Slot_1412C6D30()
    {
        IPayload_1412C6D30* pObject = (*(unsigned char*)&nValue & 1) ? (IPayload_1412C6D30*)(nValue & ~1ull) : (IPayload_1412C6D30*)this;
        if (pObject)
        {
            pObject->Destroy(0);
            sub_000000014005F1C0((Tagged14005F1C0*)this);
        }
    }
};

struct Object_1412C6D30
{
    void* p00;                    // 0x00
    Slot_1412C6D30 tSlot08;       // 0x08
    Slot_1412C6D30 tSlot30;       // 0x30
    Buffer_1412C6D30 tBuffer58;   // 0x58
    char aPad70[0x10];
    Buffer_1412C6D30 tBuffer80;   // 0x80
    char aPad98[0x10];
    Buffer_1412C6D30 tBufferA8;   // 0xA8
    char aPadC0[0x10];
    Buffer_1412C6D30 tBufferD0;   // 0xD0
    char aPadE8[0x10];
    Buffer_1412C6D30 tBufferF8;   // 0xF8
};

// Destroys the object's members in reverse order.
// Destroys an object with two callbacks and five buffers in place.
// 0x00000001412C6D30
void sub_00000001412C6D30(Object_1412C6D30* pThis)
{
    pThis->~Object_1412C6D30();
}
