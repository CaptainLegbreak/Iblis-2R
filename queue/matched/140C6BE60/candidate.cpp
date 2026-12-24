class Heap_140C6BE60
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Free(void* pMemory);
};
struct IAllocator_415AEB00 { virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Free(void*); };
IAllocator_415AEB00* sub_0000000140B3AC60(); // 0x0000000140B3AC60
struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18
void sub_0000000140063C80(void* pMemory, int nSize);   // 0x0000000140063C80
// iblis: differs the definition is recovered as void(); the sized delete takes the memory and its size
void sub_00000001405FEA90(void* pThis);   // 0x00000001405FEA90
// iblis: differs the base Widget_1405FEA90 destructor, called here as a plain function on the object

struct String_140C6BE60
{
    char* pData;
    unsigned long long nSize;
    long long nCapacity;                    // negative: the text is in aBuffer
    char aBuffer[16];

    void Destroy()
    {
        if (nCapacity >= 0)
        {
            char* p = pData;
            sub_0000000140B3AC60()->Free(p);
        }
    }
};

struct Object_140C6BE60
{
    char aBase[0x168];                      // 0x000
    String_140C6BE60 sFirst;                // 0x168
    char _unk0x190[0xF8];                   // 0x190
    String_140C6BE60 sSecond;               // 0x288
    char _unk0x2B0[0x10];                   // 0x2B0
};

// Scalar deleting destructor (compiler-made in the original): frees both strings, runs the base destructor,
// then frees when bit 0 of the flags is set, through the sized delete when bit 2 is set and the heap otherwise.
// 0x0000000140C6BE60
void* sub_0000000140C6BE60(Object_140C6BE60* pObject, unsigned int nFlags)
{
    pObject->sSecond.Destroy();
    pObject->sFirst.Destroy();
    sub_00000001405FEA90(pObject);
    if (nFlags & 1)
    {
        if (!(nFlags & 4))
            ((Heap_140C6BE60*)((char*)&g_0000000141998D18))->Free(pObject);
        else
            sub_0000000140063C80(pObject, 0x2C0);
    }
    return pObject;
}
