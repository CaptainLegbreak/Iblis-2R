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

extern void* g_00000001416AA8B0[];   // 0x00000001416AA8B0

// An inline-buffer string member.
struct SmallString_140C5CC50
{
    char* pData;
    unsigned long long nSize;
    long long nCapacity;                    // negative: inline storage
    char aInline[16];

    ~SmallString_140C5CC50()
    {
        if (nCapacity >= 0)
        {
            char* pOld = pData;
            sub_0000000140B3AC60()->Free(pOld);
        }
    }
};

struct sub_000000014005CC00_Handle;
void sub_000000014005CC00(sub_000000014005CC00_Handle* pThis);   // 0x000000014005CC00
void sub_00000001405F4490(char* pThis);   // 0x00000001405F4490
// iblis: differs called as a destructor here, with only the object (the other units disagree on its parameters too)

// A 0x28-byte member with an out-of-line destructor.
struct Entry_140C5CC50
{
    char aData[0x28];
    ~Entry_140C5CC50() { sub_000000014005CC00(reinterpret_cast<sub_000000014005CC00_Handle*>(this)); }
};

struct Tail_140C5CC50
{
    char aData[0x30];
    ~Tail_140C5CC50() { sub_00000001405F4490(aData); }
};

struct Base_140C5CC50
{
    const void* pVtbl;                      // 0x00
    char unk008[0xAC0 - 0x8];

    ~Base_140C5CC50()
    {
        sub_0000000140186700(reinterpret_cast<Owner_140186870*>(this));
    }
};

struct Object_140C5CC50 : Base_140C5CC50
{
    SmallString_140C5CC50 tName;            // 0xAC0
    char unkAE8[0xAF0 - 0xAE8];
    Entry_140C5CC50 aEntries[8];            // 0xAF0
    char unkC30[0xC40 - 0xC30];
    Tail_140C5CC50 tTail;                   // 0xC40

    ~Object_140C5CC50()
    {
        pVtbl = g_00000001416AA8B0;
    }
};

// Deleting destructor: destroys the object (its members and the base), then frees it if asked.
// 0x0000000140C5CC50
Object_140C5CC50* sub_0000000140C5CC50(Object_140C5CC50* pThis, unsigned int nFlags)
{
    pThis->~Object_140C5CC50();
    if (nFlags & 1)
    {
        if (!(nFlags & 4))
            (&g_0000000141998D18)->Free(pThis);
        else
            sub_0000000140063C80(pThis, 0xC70);
    }
    return pThis;
}
