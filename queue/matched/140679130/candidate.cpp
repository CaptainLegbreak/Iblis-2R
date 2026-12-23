struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Entry_14067B290;
void sub_000000014067B290(Entry_14067B290* pFirst, Entry_14067B290* pLast);   // 0x000000014067B290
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

// The verified widget base; only its destructor is used here.
struct Widget_14066E3D0
{
    char aData[0x168];

    ~Widget_14066E3D0();   // 0x000000014066E3D0
};

// An array of 0x2E8-byte entries; the top bit of the capacity marks storage it does not own.
struct Entries_140679130
{
    Entry_14067B290* pData;                 // 0x00
    unsigned long long nCount;              // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    ~Entries_140679130()
    {
        sub_000000014067B290(pData, (Entry_14067B290*)((char*)pData + nCount * 0x2E8));
        if (!bNotOwned)
        {
            Entry_14067B290* pOld = pData;
            sub_0000000140BB4BD0()->Free(pOld);
            pData = nullptr;
        }
    }
};

struct Panel_140679130 : Widget_14066E3D0
{
    Entries_140679130 tEntries;             // 0x168
};

// The deleting destructor: destroys the entries and the widget base, then frees the panel when asked (sized when bit 2
// of the flags is set).
// 0x0000000140679130
Panel_140679130* sub_0000000140679130(Panel_140679130* pThis, unsigned int nFlags)
{
    pThis->~Panel_140679130();
    if (nFlags & 1)
    {
        if (!(nFlags & 4))
            ((IAllocator_00000001415B6610*)g_0000000141A87F18)->Free(pThis);
        else
            sub_000000014005F410(pThis, 0xA58);
    }
    return pThis;
}
