struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Entry_14060B8F0;
void sub_000000014060B8F0(Entry_14060B8F0* pFirst, Entry_14060B8F0* pLast);   // 0x000000014060B8F0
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

// The verified widget base; only its destructor is used here.
struct Widget_1405FEA90
{
    char aData[0x168];

    ~Widget_1405FEA90();   // 0x00000001405FEA90
};

// An array of 0x2E8-byte entries; the top bit of the capacity marks storage it does not own.
struct Entries_1406097B0
{
    Entry_14060B8F0* pData;                 // 0x00
    unsigned long long nCount;              // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    ~Entries_1406097B0()
    {
        sub_000000014060B8F0(pData, (Entry_14060B8F0*)((char*)pData + nCount * 0x2E8));
        if (!bNotOwned)
        {
            Entry_14060B8F0* pOld = pData;
            sub_0000000140B3AC60()->Free(pOld);
            pData = nullptr;
        }
    }
};

struct Panel_1406097B0 : Widget_1405FEA90
{
    Entries_1406097B0 tEntries;             // 0x168
};

// The deleting destructor: destroys the entries and the widget base, then frees the panel when asked (sized when bit 2
// of the flags is set).
// 0x00000001406097B0
Panel_1406097B0* sub_00000001406097B0(Panel_1406097B0* pThis, unsigned int nFlags)
{
    pThis->~Panel_1406097B0();
    if (nFlags & 1)
    {
        if (!(nFlags & 4))
            (&g_0000000141998D18)->Free(pThis);
        else
            sub_0000000140063C80(pThis, 0xA58);
    }
    return pThis;
}
