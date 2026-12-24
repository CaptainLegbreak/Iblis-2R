struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct String_14025D300
{
    char* pData;                                // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[0x9B];                         // 0x18

    String_14025D300(String_14025D300&& other);   // 0x000000014025D300
    ~String_14025D300()
    {
        if (!bNotOwned)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};

// A record holding three names, eight ints and five flags.
struct Record_140845E20
{
    String_14025D300 aNames0;                  // 0x000
    String_14025D300 aNames1;                  // 0x0B8
    String_14025D300 aNames2;                  // 0x170
    int n228;                                   // 0x228
    int n22C;                                   // 0x22C
    int n230;                                   // 0x230
    int n234;                                   // 0x234
    int n238;                                   // 0x238
    int n23C;                                   // 0x23C
    int n240;                                   // 0x240
    int n244;                                   // 0x244
    bool b248;                                  // 0x248
    bool b249;                                  // 0x249
    bool b24A;                                  // 0x24A
    bool b24B;                                  // 0x24B
    bool b24C;                                  // 0x24C

    Record_140845E20(Record_140845E20&& o);   // 0x0000000140845E20
    Record_140845E20& operator=(Record_140845E20&& o);   // 0x0000000140845F90
    // iblis: differs the verified unit spells this move assignment as a constructor of a type named after the address
};

struct Object_140845F10;
void sub_0000000140845F10(Object_140845F10* pObject);   // 0x0000000140845F10

struct Table_1408452C0
{
    char a00[0x38];
    Record_140845E20* pBegin;           // 0x38
    Record_140845E20* pEnd;             // 0x40
};

// Removes a record by moving the last one into its place and dropping the last.
// 0x00000001408452C0
void sub_00000001408452C0(Table_1408452C0* pTable, unsigned long long nIndex)
{
    Record_140845E20 tLast(static_cast<Record_140845E20&&>(pTable->pEnd[-1]));
    pTable->pBegin[nIndex] = static_cast<Record_140845E20&&>(tLast);
    sub_0000000140845F10(reinterpret_cast<Object_140845F10*>(pTable->pEnd - 1));
    --pTable->pEnd;
}
