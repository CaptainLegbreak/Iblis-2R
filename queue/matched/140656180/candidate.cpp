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

extern void* g_0000000141659AE8[];   // 0x0000000141659AE8
extern void* g_00000001416580B0[];   // 0x00000001416580B0
struct Widget_1406569E0;
extern Widget_1406569E0* g_0000000141E07B48;   // 0x0000000141E07B48
void sub_00000001401865C0(void* pObject);   // 0x00000001401865C0

// An inline-buffer string member.
struct SmallString_140656180
{
    char* pData;
    unsigned long long nSize;
    long long nCapacity;                    // negative: inline storage
    char aInline[16];

    ~SmallString_140656180()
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
struct Entry_140656180
{
    char aData[0x28];
    ~Entry_140656180() { sub_000000014005CC00(reinterpret_cast<sub_000000014005CC00_Handle*>(this)); }
};

struct Tail_140656180
{
    char aData[0x30];
    ~Tail_140656180() { sub_00000001405F4490(aData); }
};

struct Base_140656180
{
    const void* pVtbl;                      // 0x00
    char unk008[0xA88 - 0x8];

    ~Base_140656180()
    {
        sub_0000000140186700(reinterpret_cast<Owner_140186870*>(this));
    }
};

// A 0x140-byte part with an out-of-line destructor.
struct Part_140656180
{
    char aData[0x140];
    ~Part_140656180() { sub_00000001401865C0(this); }
};

struct Panel_140656180 : Part_140656180
{
    Part_140656180 tFirst;                  // +0x140
    Part_140656180 tSecond;                 // +0x280

    ~Panel_140656180()
    {
        *reinterpret_cast<void**>(this) = g_00000001416580B0;
    }
};

// A buffer from the global allocator, freed if set.
struct Buffer_140656180
{
    void* pData;
    ~Buffer_140656180()
    {
        if (pData)
            (&g_0000000141998D18)->Free(pData);
    }
};

struct Object_140656180 : Base_140656180
{
    Panel_140656180 tPanel;                 // 0xA88
    char unkE48[0xE70 - 0xE48];
    Buffer_140656180 tBuffer;               // 0xE70
    char unkE78[0xE80 - 0xE78];
    Entry_140656180 aEntries[250];          // 0xE80
    char unk3590[0x35A0 - 0x3590];
    SmallString_140656180 tName;            // 0x35A0

    ~Object_140656180()
    {
        pVtbl = g_0000000141659AE8;
        if (((void*)g_0000000141E07B48) == this)
            g_0000000141E07B48 = (Widget_1406569E0*)nullptr;
    }
};

// Deleting destructor: clears the current-object global if it is this one, destroys the members and the base,
// then frees the object if asked.
// 0x0000000140656180
Object_140656180* sub_0000000140656180(Object_140656180* pThis, unsigned int nFlags)
{
    pThis->~Object_140656180();
    if (nFlags & 1)
    {
        if (!(nFlags & 4))
            (&g_0000000141998D18)->Free(pThis);
        else
            sub_0000000140063C80(pThis, 0x35C8);
    }
    return pThis;
}
