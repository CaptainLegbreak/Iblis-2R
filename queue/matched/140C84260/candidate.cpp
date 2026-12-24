// Deleting destructor: installs the class vtable, frees the owned buffer (when the capacity at +0x180 is not
// negative), runs the base destructor, then frees the object if asked.
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

void sub_0000000140063C80(void*, int);   // 0x0000000140063C80
// iblis: differs the other declaration takes no parameters; this call passes its arguments in registers
struct IAllocator_0000000141527E90
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18

extern void* g_00000001416AD940[];   // 0x00000001416AD940

struct sub_0000000140C84260_Buffer
{
    void* pData;                    // 0x00
    unsigned long long nCount;      // 0x08
    long long nCapacity;            // 0x10, negative: storage not owned

    void Release()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};

struct Base_1405FEA90
{
    char unk0x00[0x168];
    // 0x00000001405FEA90
    ~Base_1405FEA90();
};

struct Object_0000000140C84260 : Base_1405FEA90
{
    void* pUnk0x168;                       // 0x168
    sub_0000000140C84260_Buffer tBuffer;   // 0x170
};

// 0x0000000140C84260
Object_0000000140C84260* sub_0000000140C84260(Object_0000000140C84260* pThis, unsigned int nFlags)
{
    *(void***)pThis = g_00000001416AD940;
    pThis->tBuffer.Release();
    pThis->Base_1405FEA90::~Base_1405FEA90();
    if (nFlags & 1)
    {
        if (!(nFlags & 4))
            (&g_0000000141998D18)->Free(pThis);
        else
            sub_0000000140063C80(pThis, 0x1b0);
    }
    return pThis;
}
