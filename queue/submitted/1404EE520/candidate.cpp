struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct D2BucketTable;
void Member_140079D20(D2BucketTable* pTable);   // 0x0000000140085E30
void sub_00000001404EE5D0(void* pMember);   // 0x00000001404EE5D0
struct Table_1404F1590;
void sub_00000001404F1590(Table_1404F1590* pMember);   // 0x00000001404F1590

struct String_1404EE520
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10, negative: text is inline
    char aBuffer[16];                       // 0x18

    ~String_1404EE520()
    {
        if (nCapacity >= 0)
        {
            void* p = pData;
            sub_0000000140BB4BD0()->Free(p);
            pData = nullptr;
        }
    }
};

struct Object_1404EE520
{
    const void* volatile pVtbl;             // 0x00000
    String_1404EE520 sFirst;                // 0x00008
    char pad030[0xFFF0];
    String_1404EE520 sSecond;               // 0x10020
    char pad10048[0xFFF8];
    char aAt20040[0x20];                    // 0x20040
    char pad20060[0x20340];
    char aAt403A0[0x20];                    // 0x403A0
    char aAt403C0[1];                       // 0x403C0
};

extern const char g_0000000141737C80[];   // 0x0000000141737C80
extern const char g_0000000141737DD0[];   // 0x0000000141737DD0

// Non-deleting destructor partner: destroys the two members at 0x403C0 and 0x403A0, the members at 0x20060 and
// 0x20040, frees the two strings, and installs the base vtable.
// 0x00000001404EE520
void sub_00000001404EE520(Object_1404EE520* pThis)
{
    pThis->pVtbl = g_0000000141737C80;
    Member_140079D20(reinterpret_cast<D2BucketTable*>(reinterpret_cast<char*>(pThis) + 0x403C0));
    Member_140079D20(reinterpret_cast<D2BucketTable*>(reinterpret_cast<char*>(pThis) + 0x403A0));
    sub_00000001404EE5D0(reinterpret_cast<char*>(pThis) + 0x20060);
    sub_00000001404F1590(reinterpret_cast<Table_1404F1590*>(reinterpret_cast<char*>(pThis) + 0x20040));
    pThis->sSecond.~String_1404EE520();
    pThis->sFirst.~String_1404EE520();
    pThis->pVtbl = g_0000000141737DD0;
}
