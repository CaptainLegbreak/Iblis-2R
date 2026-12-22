// Fills a name-to-value hash table from three named flag values and registers its destructor to run at exit. It stands
// for the compiler's dynamic initializer of the table.
extern "C" int atexit(void (*pfnExit)());

// A string with a 0x7C-character buffer of its own; the capacity's top bit marks that buffer.
struct String_140C03680
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10
    char aBuffer[0x7D];             // 0x18

    String_140C03680(const char* pText);   // 0x0000000140C03680
};

struct CommandEntry_140C3C750;
void sub_00000001401EF550(CommandEntry_140C3C750* pEntry);   // 0x00000001401EF550

struct Element_1400467C0
{
    String_140C03680 tName;         // 0x00
    int nValue;                     // 0x98

    __forceinline Element_1400467C0(const char* pText, int n) : tName(pText), nValue(n) {}
    __forceinline ~Element_1400467C0() { sub_00000001401EF550(reinterpret_cast<CommandEntry_140C3C750*>(this)); }
};

struct BlzHashTable_1400467C0
{
    unsigned long long nBucketCount;   // 0x00
    void** ppBuckets;                  // 0x08
    unsigned long long nSize;          // 0x10
    float fMaxLoadFactor;              // 0x18
};
extern BlzHashTable_1400467C0 g_0000000141E53BA0;   // 0x0000000141E53BA0
// iblis: differs the table itself, as its initializer sees it

struct InsertResult_140C03730
{
    void* pNode;
    void* pBucket;
    bool bInserted;
};
void sub_0000000140C03730(BlzHashTable_1400467C0* pTable, InsertResult_140C03730* pResult, const Element_1400467C0* pElement);   // 0x0000000140C03730
void sub_00000001415BF140();   // 0x00000001415BF140

extern const char* const g_00000001416B0AB8;   // 0x00000001416B0AB8
extern const char* const g_00000001416AF9F8;   // 0x00000001416AF9F8
extern const char* const g_00000001416B0B08;   // 0x00000001416B0B08

// 0x00000001400467C0
void sub_00000001400467C0()
{
    {
        const Element_1400467C0 aPairs[3] = { { g_00000001416B0AB8, 4 }, { g_00000001416AF9F8, 0x800 }, { g_00000001416B0B08, 0x200000 } };
        g_0000000141E53BA0.nBucketCount = 8;
        g_0000000141E53BA0.nSize = 0;
        g_0000000141E53BA0.ppBuckets = nullptr;
        g_0000000141E53BA0.fMaxLoadFactor = 1.0f;
        for (const Element_1400467C0* p = aPairs; p != aPairs + 3; ++p)
        {
            InsertResult_140C03730 tResult;
            sub_0000000140C03730(&g_0000000141E53BA0, &tResult, p);
        }
    }
    atexit(sub_00000001415BF140);
}
