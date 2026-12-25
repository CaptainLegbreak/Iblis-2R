struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct D2BucketTable;
void Member_14006EFD0(D2BucketTable* pTable);   // 0x0000000140077120
void sub_00000001404A1800(void* pMember);   // 0x00000001404A1800
struct Table_1404A4590;
void sub_00000001404A4590(Table_1404A4590* pMember);   // 0x00000001404A4590

struct String_1404A1750
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10, negative: text is inline
    char aBuffer[16];                       // 0x18

    ~String_1404A1750()
    {
        if (nCapacity >= 0)
        {
            void* p = pData;
            sub_0000000140B3AC60()->Free(p);
            pData = nullptr;
        }
    }
};

struct Object_1404A1750
{
    const void* volatile pVtbl;             // 0x00000
    String_1404A1750 sFirst;                // 0x00008
    char pad030[0xFFF0];
    String_1404A1750 sSecond;               // 0x10020
    char pad10048[0xFFF8];
    char aAt20040[0x20];                    // 0x20040
    char pad20060[0x20340];
    char aAt403A0[0x20];                    // 0x403A0
    char aAt403C0[1];                       // 0x403C0
};

extern const char g_000000014164B178[];   // 0x000000014164B178
extern const char g_000000014164B2C8[];   // 0x000000014164B2C8

// Non-deleting destructor partner: destroys the two members at 0x403C0 and 0x403A0, the members at 0x20060 and
// 0x20040, frees the two strings, and installs the base vtable.
// 0x00000001404A1750
void sub_00000001404A1750(Object_1404A1750* pThis)
{
    pThis->pVtbl = g_000000014164B178;
    Member_14006EFD0(reinterpret_cast<D2BucketTable*>(reinterpret_cast<char*>(pThis) + 0x403C0));
    Member_14006EFD0(reinterpret_cast<D2BucketTable*>(reinterpret_cast<char*>(pThis) + 0x403A0));
    sub_00000001404A1800(reinterpret_cast<char*>(pThis) + 0x20060);
    sub_00000001404A4590(reinterpret_cast<Table_1404A4590*>(reinterpret_cast<char*>(pThis) + 0x20040));
    pThis->sSecond.~String_1404A1750();
    pThis->sFirst.~String_1404A1750();
    pThis->pVtbl = g_000000014164B2C8;
}
