using U64 = unsigned long long;

struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0
struct String_1400357E0
{
    char* pData;                            // 0x00
    U64 nSize;                              // 0x08
    U64 nCapacity;                          // 0x10
    char aBuffer[16];                       // 0x18
    String_1400357E0(const String_1400357E0& tSource) { sub_000000014005CDB0(this, tSource.pData, tSource.nSize); }
};

struct Tree_140510DA0
{
    void* pRoot;                            // 0x00
    void* pFirst;                           // 0x08
    void* pLast;                            // 0x10
    unsigned char nColor;                   // 0x18
    U64 nSize;                              // 0x20
};
Tree_140510DA0* sub_000000014145F540(Tree_140510DA0* pThis, const Tree_140510DA0* pOther);   // 0x000000014145F540

struct Record_14145F820
{
    String_1400357E0 tName;                 // 0x00
    U64 a28[5];                             // 0x28
    Tree_140510DA0 tTree;                   // 0x50
    U64 a78[7];                             // 0x78

    Record_14145F820(const Record_14145F820& tOther);
};

// Copy constructor: the name, five words, the tree (copied node by node) and seven more words.
// 0x000000014145F820
Record_14145F820::Record_14145F820(const Record_14145F820& tOther) : tName(tOther.tName)
{
    for (int i = 0; i < 5; ++i)
        a28[i] = tOther.a28[i];
    sub_000000014145F540(&tTree, &tOther.tTree);
    for (int i = 0; i < 7; ++i)
        a78[i] = tOther.a78[i];
}
