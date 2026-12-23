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

extern void* g_00000001417466C0[];   // 0x00000001417466C0
extern void* g_0000000141744D40[];   // 0x0000000141744D40
extern void* g_0000000141EF6E18;   // 0x0000000141EF6E18
void sub_00000001401C89E0(void* pObject);   // 0x00000001401C89E0

// An inline-buffer string member.
struct SmallString_1406C5A60
{
    char* pData;
    unsigned long long nSize;
    long long nCapacity;                    // negative: inline storage
    char aInline[16];

    ~SmallString_1406C5A60()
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
struct Entry_1406C5A60
{
    char aData[0x28];
    ~Entry_1406C5A60() { sub_000000014005CBF0(reinterpret_cast<sub_000000014005CBF0_Handle*>(this)); }
};

struct Tail_1406C5A60
{
    char aData[0x30];
    ~Tail_1406C5A60() { sub_0000000140663DD0(aData); }
};

struct Base_1406C5A60
{
    const void* pVtbl;                      // 0x00
    char unk008[0xA88 - 0x8];

    ~Base_1406C5A60()
    {
        sub_00000001401C8B20(reinterpret_cast<Owner_1401C8C90*>(this));
    }
};

// A 0x140-byte part with an out-of-line destructor.
struct Part_1406C5A60
{
    char aData[0x140];
    ~Part_1406C5A60() { sub_00000001401C89E0(this); }
};

struct Panel_1406C5A60 : Part_1406C5A60
{
    Part_1406C5A60 tFirst;                  // +0x140
    Part_1406C5A60 tSecond;                 // +0x280

    ~Panel_1406C5A60()
    {
        *reinterpret_cast<void**>(this) = g_0000000141744D40;
    }
};

// A buffer from the global allocator, freed if set.
struct Buffer_1406C5A60
{
    void* pData;
    ~Buffer_1406C5A60()
    {
        if (pData)
            ((IAllocator_00000001415B6610*)g_0000000141A87F18)->Free(pData);
    }
};

struct Object_1406C5A60 : Base_1406C5A60
{
    Panel_1406C5A60 tPanel;                 // 0xA88
    char unkE48[0xE70 - 0xE48];
    Buffer_1406C5A60 tBuffer;               // 0xE70
    char unkE78[0xE80 - 0xE78];
    Entry_1406C5A60 aEntries[250];          // 0xE80
    char unk3590[0x35A0 - 0x3590];
    SmallString_1406C5A60 tName;            // 0x35A0

    ~Object_1406C5A60()
    {
        pVtbl = g_00000001417466C0;
        if (g_0000000141EF6E18 == this)
            g_0000000141EF6E18 = nullptr;
    }
};

// Deleting destructor: clears the current-object global if it is this one, destroys the members and the base,
// then frees the object if asked.
// 0x00000001406C5A60
Object_1406C5A60* sub_00000001406C5A60(Object_1406C5A60* pThis, unsigned int nFlags)
{
    pThis->~Object_1406C5A60();
    if (nFlags & 1)
    {
        if (!(nFlags & 4))
            ((IAllocator_00000001415B6610*)g_0000000141A87F18)->Free(pThis);
        else
            sub_000000014005F410(pThis, 0x35C8);
    }
    return pThis;
}
