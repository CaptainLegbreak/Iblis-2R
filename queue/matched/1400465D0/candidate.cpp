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
extern BlzHashTable_1400465D0 g_0000000141D64890;   // 0x0000000141D64890

struct InsertResult_140B88CB0
{
    void* pNode;
    void* pBucket;
    bool bInserted;
};
void sub_0000000140B88CB0(BlzHashTable_1400465D0* pTable, InsertResult_140B88CB0* pResult, const Element_1400465D0* pElement);   // 0x0000000140B88CB0
void sub_0000000141530990();   // 0x0000000141530990

extern const char* const g_00000001415C9448;   // 0x00000001415C9448
extern const char* const g_00000001415C9548;   // 0x00000001415C9548
extern const char* const g_00000001415C9688;   // 0x00000001415C9688

// 0x00000001400465D0
void sub_00000001400465D0()
{
    {
        const Element_1400465D0 aPairs[3] = { { g_00000001415C9448, 0 }, { g_00000001415C9548, 1 }, { g_00000001415C9688, 2 } };
        g_0000000141D64890.nBucketCount = 8;
        g_0000000141D64890.nSize = 0;
        g_0000000141D64890.ppBuckets = nullptr;
        g_0000000141D64890.fMaxLoadFactor = 1.0f;
        for (const Element_1400465D0* p = aPairs; p != aPairs + 3; ++p)
        {
            InsertResult_140B88CB0 tResult;
            sub_0000000140B88CB0(&g_0000000141D64890, &tResult, p);
        }
    }
    atexit(sub_0000000141530990);
}
