struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

void sub_000000014005F410(void*, int);   // 0x000000014005F410
// iblis: differs the other declaration takes no parameters; this call passes its arguments in registers
struct IAllocator_00000001415B6610
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
extern char g_0000000141A87F18[];   // 0x0000000141A87F18
// iblis: differs the allocator object is called through its vtable here; char[] elsewhere only takes its address

struct Owner_1401C8C90;
void sub_00000001401C8B20(Owner_1401C8C90* pObject);   // 0x00000001401C8B20

extern void* g_0000000141797F28[];   // 0x0000000141797F28

// An inline-buffer string member.
struct SmallString_140CDD360
{
    char* pData;
    unsigned long long nSize;
    long long nCapacity;                    // negative: inline storage
    char aInline[16];

    ~SmallString_140CDD360()
    {
        if (nCapacity >= 0)
        {
            char* pOld = pData;
            sub_0000000140BB4BD0()->Free(pOld);
        }
    }
};

struct sub_000000014005CBF0_Handle;
void sub_000000014005CBF0(sub_000000014005CBF0_Handle* pThis);   // 0x000000014005CBF0
void sub_0000000140663DD0(char* pThis);   // 0x0000000140663DD0
// iblis: differs called as a destructor here, with only the object (the other units disagree on its parameters too)

// A 0x28-byte member with an out-of-line destructor.
struct Entry_140CDD360
{
    char aData[0x28];
    ~Entry_140CDD360() { sub_000000014005CBF0(reinterpret_cast<sub_000000014005CBF0_Handle*>(this)); }
};

struct Tail_140CDD360
{
    char aData[0x30];
    ~Tail_140CDD360() { sub_0000000140663DD0(aData); }
};

struct Base_140CDD360
{
    const void* pVtbl;                      // 0x00
    char unk008[0xAC0 - 0x8];

    ~Base_140CDD360()
    {
        sub_00000001401C8B20(reinterpret_cast<Owner_1401C8C90*>(this));
    }
};

struct Object_140CDD360 : Base_140CDD360
{
    SmallString_140CDD360 tName;            // 0xAC0
    char unkAE8[0xAF0 - 0xAE8];
    Entry_140CDD360 aEntries[8];            // 0xAF0
    char unkC30[0xC40 - 0xC30];
    Tail_140CDD360 tTail;                   // 0xC40

    ~Object_140CDD360()
    {
        pVtbl = g_0000000141797F28;
    }
};

// Deleting destructor: destroys the object (its members and the base), then frees it if asked.
// 0x0000000140CDD360
Object_140CDD360* sub_0000000140CDD360(Object_140CDD360* pThis, unsigned int nFlags)
{
    pThis->~Object_140CDD360();
    if (nFlags & 1)
    {
        if (!(nFlags & 4))
            ((IAllocator_00000001415B6610*)g_0000000141A87F18)->Free(pThis);
        else
            sub_000000014005F410(pThis, 0xC70);
    }
    return pThis;
}
