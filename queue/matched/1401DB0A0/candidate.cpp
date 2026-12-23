struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18
void Virtual12(void* pMemory, int nSize);   // 0x000000014005F410
// iblis: differs the definition is recovered as void(); the sized delete takes the memory and its size
void sub_0000000140663DD0(void* pThis);   // 0x0000000140663DD0
// iblis: differs the verified tree declares four pointer parameters; this call passes only rcx
void sub_00000001401DACA0(void* pThis);   // 0x00000001401DACA0
// iblis: differs the verified tree names this as a destructor with no parameters; this call passes the object in rcx
extern const char g_0000000141720118[];   // 0x0000000141720118

struct String_1401DB0A0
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
            sub_0000000140BB4BD0()->Free(p);
        }
    }
};

struct Table_1670A0;
extern void* g_0000000141EF6918;   // 0x0000000141EF6918
void sub_00000001401670A0(Table_1670A0* pDispatcher, unsigned long long nHash);   // 0x00000001401670A0

struct Object_1401DB0A0
{
    const void* volatile pVtbl;             // 0x000
    char aBase[0x5D0];                      // 0x008
    String_1401DB0A0 sFirst;                // 0x5D8
    String_1401DB0A0 sSecond;               // 0x600
    char pad628[0x18];                      // 0x628
    char aAt640[0x10];                      // 0x640
    char aAt650[1];                         // 0x650
};

// Scalar deleting destructor: drops its registration, destroys the members at 0x650 and 0x640 and the two strings, runs the base destructor, then
// frees the object when bit 0 is set (sized delete when bit 2 is set).
// 0x00000001401DB0A0
Object_1401DB0A0* sub_00000001401DB0A0(Object_1401DB0A0* pThis, unsigned int nFlags)
{
    pThis->pVtbl = g_0000000141720118;
    sub_00000001401670A0(reinterpret_cast<Table_1670A0*>(g_0000000141EF6918), 0xFCD8050D13589CE6ull);
    sub_0000000140663DD0(pThis->aAt650);
    sub_0000000140663DD0(pThis->aAt640);
    pThis->sSecond.Destroy();
    pThis->sFirst.Destroy();
    sub_00000001401DACA0(pThis);
    if (nFlags & 1)
    {
        if (!(nFlags & 4))
            reinterpret_cast<IAllocator_415AEB00*>((char*)&g_0000000141A87F18)->Free(pThis);
        else
            Virtual12(pThis, 0x6B0);
    }
    return pThis;
}
