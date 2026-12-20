struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct String_140035890
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
};

void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0

struct Name_140C057D0
{
    String_140035890 tString;

    Name_140C057D0(const char* pText, unsigned long long nLength)
    {
        sub_000000014005CDA0(&tString, pText, nLength);
    }
};

// String passed by value; a negative capacity (top bit set) marks storage it does not own.
struct StringArg_140C057D0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10

    ~StringArg_140C057D0()
    {
        if (nCapacity >= 0)
        {
            char* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};

// String with a buffer of its own; the capacity's top bit marks that buffer.
struct LocalString_140C057D0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aBuffer[0x38];                     // 0x18

    LocalString_140C057D0()
    {
        nSize = 0;
        pData = aBuffer;
        nCapacity = 0x800000000000000FULL;
        *pData = 0;
    }
};

struct Object_140C057D0
{
    Name_140C057D0 tName;                   // 0x00
    char unk0x18[0x78 - 0x18];
    bool b78;                               // 0x78
    void* p80;                              // 0x80
    void* p88;                              // 0x88
    LocalString_140C057D0 tText;            // 0x90
    bool bE0;                               // 0xE0
    char unk0xE1[0xF0 - 0xE1];
    bool bF0;                               // 0xF0
    char unk0xF1[0x218 - 0xF1];
    bool b218;                              // 0x218
    char unk0x219[0x224 - 0x219];
    bool b224;                              // 0x224

    Object_140C057D0(StringArg_140C057D0 tSource, void* pOwner);
};

// 0x0000000140C057D0
Object_140C057D0::Object_140C057D0(StringArg_140C057D0 tSource, void* pOwner)
    : tName(tSource.pData, tSource.nSize), b78(false), p80(pOwner), p88(nullptr), bE0(false), bF0(false), b218(false), b224(false)
{
}
