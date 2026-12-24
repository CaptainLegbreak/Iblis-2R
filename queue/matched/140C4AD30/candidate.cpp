struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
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

struct Owner_140186870;
void sub_0000000140186700(Owner_140186870* pObject);   // 0x0000000140186700

extern void* g_00000001416A9280[];   // 0x00000001416A9280
extern void* g_00000001416A84B0[];   // 0x00000001416A84B0

// An inline-buffer string member.
struct SmallString_140C4AD30
{
    char* pData;
    unsigned long long nSize;
    long long nCapacity;                    // negative: inline storage
    char aInline[16];

    ~SmallString_140C4AD30()
    {
        if (nCapacity >= 0)
        {
            char* pOld = pData;
            sub_0000000140B3AC60()->Free(pOld);
        }
    }
};

struct Base_140C4AD30
{
    const void* pVtbl;                      // 0x00
    char unk008[0xA90 - 0x8];

    ~Base_140C4AD30()
    {
        sub_0000000140186700(reinterpret_cast<Owner_140186870*>(this));
    }
};

struct Middle_140C4AD30 : Base_140C4AD30
{
    SmallString_140C4AD30 tFirst;           // 0xA90

    ~Middle_140C4AD30()
    {
        pVtbl = g_00000001416A84B0;
    }
};

struct Object_140C4AD30 : Middle_140C4AD30
{
    char unkAB8[0xAD0 - 0xAB8];
    SmallString_140C4AD30 tSecond;          // 0xAD0

    ~Object_140C4AD30()
    {
        pVtbl = g_00000001416A9280;
    }
};

// Deleting destructor: destroys the object (its two strings and the bases), then frees it if asked.
// 0x0000000140C4AD30
Object_140C4AD30* sub_0000000140C4AD30(Object_140C4AD30* pThis, unsigned int nFlags)
{
    pThis->~Object_140C4AD30();
    if (nFlags & 1)
    {
        if (!(nFlags & 4))
            (&g_0000000141998D18)->Free(pThis);
        else
            sub_0000000140063C80(pThis, 0xB10);
    }
    return pThis;
}
