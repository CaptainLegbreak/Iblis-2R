struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct String_1402A5050
{
    char* pData;                                // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[0x9B];                         // 0x18

    String_1402A5050(String_1402A5050&& other);   // 0x00000001402A5050
    ~String_1402A5050()
    {
        if (!bNotOwned)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};

// A record holding three names, eight ints and five flags.
struct Record_1408B72A0
{
    String_1402A5050 aNames0;                  // 0x000
    String_1402A5050 aNames1;                  // 0x0B8
    String_1402A5050 aNames2;                  // 0x170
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

    Record_1408B72A0(Record_1408B72A0&& o);   // 0x00000001408B72A0
    Record_1408B72A0& operator=(Record_1408B72A0&& o);   // 0x00000001408B7410
    // iblis: differs the verified unit spells this move assignment as a constructor of a type named after the address
};

struct Object_1408B7390;
void sub_00000001408B7390(Object_1408B7390* pObject);   // 0x00000001408B7390

struct Table_1408B6740
{
    char a00[0x38];
    Record_1408B72A0* pBegin;           // 0x38
    Record_1408B72A0* pEnd;             // 0x40
};

// Removes a record by moving the last one into its place and dropping the last.
// 0x00000001408B6740
void sub_00000001408B6740(Table_1408B6740* pTable, unsigned long long nIndex)
{
    Record_1408B72A0 tLast(static_cast<Record_1408B72A0&&>(pTable->pEnd[-1]));
    pTable->pBegin[nIndex] = static_cast<Record_1408B72A0&&>(tLast);
    sub_00000001408B7390(reinterpret_cast<Object_1408B7390*>(pTable->pEnd - 1));
    --pTable->pEnd;
}
