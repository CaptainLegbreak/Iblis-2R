struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18
void Virtual12(void* pMemory, int nSize);   // 0x0000000140063C80
// iblis: differs the definition is recovered as void(); the sized delete takes the memory and its size
void sub_00000001405F4490(void* pThis);   // 0x00000001405F4490
// iblis: differs the verified tree declares four pointer parameters; this call passes only rcx
void sub_0000000140198230(void* pThis);   // 0x0000000140198230
// iblis: differs the verified tree names this as a destructor with no parameters; this call passes the object in rcx
extern const char g_0000000141633EC8[];   // 0x0000000141633EC8

struct String_140198630
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10, negative: text is inline
    char aBuffer[16];                       // 0x18

    void Destroy()
    {
        if (nCapacity >= 0)
        {
            char* p = pData;
            sub_0000000140B3AC60()->Free(p);
        }
    }
};

struct Table_1670A0;
extern void* g_0000000141E076B0;   // 0x0000000141E076B0
void sub_0000000140138BC0(Table_1670A0* pDispatcher, unsigned long long nHash);   // 0x0000000140138BC0

struct Object_140198630
{
    const void* volatile pVtbl;             // 0x000
    char aBase[0x5D0];                      // 0x008
    String_140198630 sFirst;                // 0x5D8
    String_140198630 sSecond;               // 0x600
    char pad628[0x18];                      // 0x628
    char aAt640[0x10];                      // 0x640
    char aAt650[1];                         // 0x650
};

// Scalar deleting destructor: drops its registration, destroys the members at 0x650 and 0x640 and the two strings, runs the base destructor, then
// frees the object when bit 0 is set (sized delete when bit 2 is set).
// 0x0000000140198630
Object_140198630* sub_0000000140198630(Object_140198630* pThis, unsigned int nFlags)
{
    pThis->pVtbl = g_0000000141633EC8;
    sub_0000000140138BC0(reinterpret_cast<Table_1670A0*>(g_0000000141E076B0), 0xFCD8050D13589CE6ull);
    sub_00000001405F4490(pThis->aAt650);
    sub_00000001405F4490(pThis->aAt640);
    pThis->sSecond.Destroy();
    pThis->sFirst.Destroy();
    sub_0000000140198230(pThis);
    if (nFlags & 1)
    {
        if (!(nFlags & 4))
            reinterpret_cast<IAllocator_415AEB00*>((char*)&g_0000000141998D18)->Free(pThis);
        else
            Virtual12(pThis, 0x6B0);
    }
    return pThis;
}
