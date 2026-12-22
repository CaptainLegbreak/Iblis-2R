struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory) noexcept;
};
IAllocator_415AEB00* sub_0000000140BB4BD0() noexcept;   // 0x0000000140BB4BD0

// A string with a 16-character buffer; a negative capacity means the storage is not owned.
struct String_140D1C920
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10
    char aBuffer[16];                       // 0x18

    ~String_140D1C920()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};

// The same string with a 155-character buffer.
struct BigString_140D1C920
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10
    char aBuffer[0xA0];                     // 0x18

    ~BigString_140D1C920()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};

struct Record_CBDF60
{
    char a000[0x30];
    unsigned short wName;                   // 0x30
    char a032[0x1E];
    String_140D1C920 tName;                 // 0x50
    int nPriority;                          // 0x78
    char a07C[4];
    BigString_140D1C920 tText;              // 0x80
    char a138[0xB0];

    Record_CBDF60(const Record_CBDF60& tOther) noexcept;   // 0x0000000140CBDF60
    // iblis: differs the verified unit spells this copy constructor as a free function that constructs in place
};

const char* sub_00000001404C3B50(unsigned short,void*); // 0x00000001404C3B50
int sub_0000000140BC5FB0(void* pFirst, void* pSecond);   // 0x0000000140BC5FB0
extern void* g_00000001419F0968; // 0x00000001419F0968

// Orders records by their names' text; the records are taken by value.
inline bool NameBefore(Record_CBDF60 tLeft, Record_CBDF60 tRight)
{
    int nResult = sub_0000000140BC5FB0((void*)sub_00000001404C3B50(tLeft.wName, g_00000001419F0968), (void*)sub_00000001404C3B50(tRight.wName, g_00000001419F0968));
    return nResult < 0;
}

// 0x0000000140D1CA20
bool sub_0000000140D1CA20(void* pThis, const Record_CBDF60* pLeft, const Record_CBDF60* pRight)
{
    return NameBefore(*pLeft, *pRight);
}
