// A vector that starts in a place of its own for N elements; the top bit of the capacity says that it still is there.
template<class T, unsigned long long N> struct InlineVector_1402C4C50
{
    T* pData;                               // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bInline : 1;
    alignas(8) char aInline[N * sizeof(T)]; // 0x18

    InlineVector_1402C4C50() : pData(reinterpret_cast<T*>(aInline)), nSize(0), nCapacity(N), bInline(1) {}
};
struct List_1402C4C50
{
    List_1402C4C50* pPrev;                  // 0x00
    List_1402C4C50* pNext;                  // 0x08
    unsigned long long nSize;               // 0x10

    List_1402C4C50() : pPrev(this), pNext(this), nSize(0) {}
};
struct Vector_1402C4C50
{
    void* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10

    Vector_1402C4C50() : pData(nullptr), nSize(0), nCapacity(0) {}
};
struct Pointer_1402C4C50
{
    void* p;                                // 0x00

    Pointer_1402C4C50() : p(nullptr) {}
};
struct HashSet_1402C4C50
{
    unsigned long long nBucketCount;        // 0x00
    void** ppBuckets;                       // 0x08
    unsigned long long nSize;               // 0x10
    float fMaxLoadFactor;                   // 0x18

    HashSet_1402C4C50() : nBucketCount(8)
    {
        nSize = 0;
        ppBuckets = nullptr;
        fMaxLoadFactor = 1.0f;
    }
};
struct BitBuffer_1402C4C50
{
    void* pBuffer;                          // 0x00
    unsigned long long nBits;               // 0x08
    unsigned long long nPos;                // 0x10
    unsigned long long nCache;              // 0x18
    int nCacheBits;                         // 0x20
};
struct Data_1402C4C50
{
    int a00[3];                             // 0x00
};
struct Table_1402C4C50
{
    int a00[9];                             // 0x00
};
struct Element40_1402C4C50 { int a00[16]; };
struct Element10_1402C4C50 { int a00[4]; };
struct Element710_1402C4C50 { int a00[0x710 / 4]; };
struct Element14_1402C4C50 { int a00[5]; };

struct D2GameStrc
{
    char unk0x00000[0x190];
    Pointer_1402C4C50 p190;                       // 0x00190
    Pointer_1402C4C50 p198;                       // 0x00198
    Pointer_1402C4C50 p1A0;                       // 0x001A0
    char unk0x001A8[8];
    Vector_1402C4C50 t1B0;                  // 0x001B0
    char unk0x001C8[0x3838 - 0x1C8];
    InlineVector_1402C4C50<Element40_1402C4C50, 64> t3838;    // 0x03838
    char unk0x04850[0x57E8 - 0x4850];
    Pointer_1402C4C50 p57E8;                      // 0x057E8
    char unk0x057F0[0x5808 - 0x57F0];
    List_1402C4C50 t5808;                   // 0x05808
    InlineVector_1402C4C50<Element10_1402C4C50, 55> t5820;    // 0x05820
    InlineVector_1402C4C50<Element710_1402C4C50, 40> t5BA8;   // 0x05BA8
    int n17640 = 0;                         // 0x17640
    int n17644 = 1;                         // 0x17644
    int n17648;                             // 0x17648
    bool b1764C = false;                    // 0x1764C
    char unk0x1764D[0x17680 - 0x1764D];
    BitBuffer_1402C4C50 t17680 = {};        // 0x17680
    int n176A8 = 0;                         // 0x176A8
    Vector_1402C4C50 t176B0;                // 0x176B0
    Data_1402C4C50 t176C8 = {};             // 0x176C8
    Vector_1402C4C50 t176D8;                // 0x176D8
    char n176F0 = 0;                        // 0x176F0
    HashSet_1402C4C50 t176F8;               // 0x176F8
    int n17718 = 0;                         // 0x17718
    Table_1402C4C50 t1771C{};              // 0x1771C
    char unk0x17740[0x17958 - 0x17740];
    InlineVector_1402C4C50<Element14_1402C4C50, 16> t17958;   // 0x17958
    Vector_1402C4C50 t17AB0;                // 0x17AB0
    char unk0x17AC8[8];
    Vector_1402C4C50 t17AD0;                // 0x17AD0
    Vector_1402C4C50 t17AE8;                // 0x17AE8
    char unk0x17B00[8];
    Pointer_1402C4C50 p17B08;                     // 0x17B08
    HashSet_1402C4C50 t17B10;               // 0x17B10
    HashSet_1402C4C50 t17B30;               // 0x17B30

    D2GameStrc();
};
static_assert(sizeof(D2GameStrc) == 0x17B50, "");

// 0x00000001402C4C50
D2GameStrc::D2GameStrc()
{
}
