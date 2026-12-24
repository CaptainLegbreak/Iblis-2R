// Fills a name-to-value hash table from three named values and registers its destructor to run at exit. It stands
// for the compiler's dynamic initializer of the table.
extern "C" int atexit(void (*pfnExit)());

// A string with a 0x7C-character buffer of its own; the capacity's top bit marks that buffer.
struct String_140B88C00
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10
    char aBuffer[0x7D];             // 0x18

    String_140B88C00(const char* pText);   // 0x0000000140B88C00
};

struct CommandEntry_140BC1320;
void sub_000000014005FB00(CommandEntry_140BC1320* pEntry);   // 0x000000014005FB00

struct Element_1400465D0
{
    String_140B88C00 tName;         // 0x00
    int nValue;                     // 0x98

    __forceinline Element_1400465D0(const char* pText, int n) : tName(pText), nValue(n) {}
    __forceinline ~Element_1400465D0() { sub_000000014005FB00(reinterpret_cast<CommandEntry_140BC1320*>(this)); }
};

struct BlzHashTable_1400465D0
{
    unsigned long long nBucketCount;   // 0x00
    void** ppBuckets;                  // 0x08
    unsigned long long nSize;          // 0x10
    float fMaxLoadFactor;              // 0x18
};
extern BlzHashTable_1400465D0 g_0000000141D647F8;   // 0x0000000141D647F8

struct InsertResult_140B88CB0
{
    void* pNode;
    void* pBucket;
    bool bInserted;
};
void sub_0000000140B88CB0(BlzHashTable_1400465D0* pTable, InsertResult_140B88CB0* pResult, const Element_1400465D0* pElement);   // 0x0000000140B88CB0
void sub_00000001415309A0();   // 0x00000001415309A0

extern const char* const g_00000001415CAB98;   // 0x00000001415CAB98
extern const char* const g_00000001415CAB90;   // 0x00000001415CAB90
extern const char* const g_00000001415CABA0;   // 0x00000001415CABA0

// 0x0000000140046710
void sub_0000000140046710()
{
    {
        const Element_1400465D0 aPairs[3] = { { g_00000001415CAB98, 4 }, { g_00000001415CAB90, 0x800 }, { g_00000001415CABA0, 0x200000 } };
        g_0000000141D647F8.nBucketCount = 8;
        g_0000000141D647F8.nSize = 0;
        g_0000000141D647F8.ppBuckets = nullptr;
        g_0000000141D647F8.fMaxLoadFactor = 1.0f;
        for (const Element_1400465D0* p = aPairs; p != aPairs + 3; ++p)
        {
            InsertResult_140B88CB0 tResult;
            sub_0000000140B88CB0(&g_0000000141D647F8, &tResult, p);
        }
    }
    atexit(sub_00000001415309A0);
}
