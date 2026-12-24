// 0x000000014106A7C0  looks up a value by a pair of protobuf keys: copies both key messages into a pair, asks the
// map for the matching entry and returns the entry's value (+0x48), or 0 when there is none.

extern "C" void* __cdecl memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)

extern void* g_00000001416DE3E8[];   // 0x00000001416DE3E8
extern const char g_000000014167F0C8[];   // 0x000000014167F0C8

void sub_0000000140A02FE0(void* pMember);   // 0x0000000140A02FE0

struct Metadata_14106A7C0
{
    void* pFields;
    ~Metadata_14106A7C0()
    {
        sub_0000000140A02FE0(this);
    }
};

struct MessageBase_14106A7C0
{
    const void* pVtbl;
    ~MessageBase_14106A7C0()
    {
        pVtbl = g_000000014167F0C8;
    }
};

struct Message_00000001410F1350 : MessageBase_14106A7C0
{
    Metadata_14106A7C0 internal_metadata;       // 0x08
    unsigned int has_bits[1];                   // 0x10
    int nCachedSize;                            // 0x14
    unsigned int f_18;                          // 0x18
    unsigned char pad_1C[4];                    // 0x1C

    Message_00000001410F1350(const Message_00000001410F1350& from)
    {
        pVtbl = g_00000001416DE3E8;
        internal_metadata.pFields = 0;
        nCachedSize = 0;
        f_18 = 0;
        memset(has_bits, 0, sizeof(has_bits));
        MergeFrom(from);
    }
    ~Message_00000001410F1350()
    {
        pVtbl = g_00000001416DE3E8;
    }
    void MergeFrom(const Message_00000001410F1350& from);   // 0x00000001410F1350
};

struct Key_14106A7C0
{
    Message_00000001410F1350 tFirst;            // 0x00
    Message_00000001410F1350 tSecond;           // 0x20

    Key_14106A7C0(const Message_00000001410F1350& tA, const Message_00000001410F1350& tB) : tFirst(tA), tSecond(tB) {}
};

struct Entry_14106A7C0
{
    char aUnk00[0x48];
    unsigned long long nValue;                  // 0x48
};

struct Map_14106A7C0
{
    Entry_14106A7C0* Find(const Key_14106A7C0& tKey);
};

struct Iterator_14106A7C0
{
    Entry_14106A7C0* pEntry;
    void* pBucket;
    void* pTable;
};

struct Table_1410B2620
{
    Iterator_14106A7C0 sub_00000001410B2620(const Key_14106A7C0& tKey);   // 0x00000001410B2620
};

// 0x000000014106A7C0
unsigned long long sub_000000014106A7C0(const Message_00000001410F1350& tFirst, const Message_00000001410F1350& tSecond, Table_1410B2620* pTable)
{
    Key_14106A7C0 tKey(tFirst, tSecond);
    Iterator_14106A7C0 tFound = pTable->sub_00000001410B2620(tKey);
    return tFound.pEntry ? tFound.pEntry->nValue : 0;
}
