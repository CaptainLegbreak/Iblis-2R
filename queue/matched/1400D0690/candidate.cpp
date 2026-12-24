struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

// A string with a 16-byte inline buffer; the capacity's top bit marks storage it doesn't own.
struct String_00000001400376C0
{
    char* pData;                // 0x00
    unsigned long long nSize;   // 0x08
    unsigned long long nCapacity;   // 0x10
    char aInline[0x10];         // 0x18

    String_00000001400376C0()
    {
        pData = aInline;
        nSize = 0;
        nCapacity = 0x800000000000000FULL;
        aInline[0] = 0;
    }

    ~String_00000001400376C0()
    {
        if ((nCapacity & 0x8000000000000000ULL) == 0)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};

int sub_00000001400D05A0(void* pFirst, void* pSecond, const char* szFormat, ...);   // 0x00000001400D05A0
bool sub_0000000140B881A0(void* pSource, String_00000001400376C0* pName);   // 0x0000000140B881A0

struct Entry_1400D0690
{
    char pad00[0x40];
    void* pSource;          // 0x40
    char pad48[0xFF - 0x48];
    char szName[0x32];      // 0xFF
};

// Fills in an empty name from the entry's source.
// 0x00000001400D0690
void sub_00000001400D0690(Entry_1400D0690* pEntry)
{
    if (!pEntry)
        return;
    if (pEntry->szName[0])
        return;
    String_00000001400376C0 tName;
    if (sub_0000000140B881A0(pEntry->pSource, &tName))
        sub_00000001400D05A0(pEntry->szName, (void*)0x32, "%s", tName.pData);
}
