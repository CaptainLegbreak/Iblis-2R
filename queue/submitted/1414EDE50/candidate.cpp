using U64 = unsigned long long;

struct String_140035890;
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0
struct String_140035890
{
    char* pData;                            // 0x00
    U64 nSize;                              // 0x08
    U64 nCapacity;                          // 0x10
    char aBuffer[16];                       // 0x18
    String_140035890(const String_140035890& tSource) { sub_000000014005CDA0(this, tSource.pData, tSource.nSize); }
};

struct Tree_14057F7B0
{
    void* pRoot;                            // 0x00
    void* pFirst;                           // 0x08
    void* pLast;                            // 0x10
    unsigned char nColor;                   // 0x18
    U64 nSize;                              // 0x20
};
Tree_14057F7B0* sub_00000001414EDB70(Tree_14057F7B0* pThis, const Tree_14057F7B0* pOther);   // 0x00000001414EDB70

struct Record_1414EDE50
{
    String_140035890 tName;                 // 0x00
    U64 a28[5];                             // 0x28
    Tree_14057F7B0 tTree;                   // 0x50
    U64 a78[7];                             // 0x78

    Record_1414EDE50(const Record_1414EDE50& tOther);
};

// Copy constructor: the name, five words, the tree (copied node by node) and seven more words.
// 0x00000001414EDE50
Record_1414EDE50::Record_1414EDE50(const Record_1414EDE50& tOther) : tName(tOther.tName)
{
    for (int i = 0; i < 5; ++i)
        a28[i] = tOther.a28[i];
    sub_00000001414EDB70(&tTree, &tOther.tTree);
    for (int i = 0; i < 7; ++i)
        a78[i] = tOther.a78[i];
}
