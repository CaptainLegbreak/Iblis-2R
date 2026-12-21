// 0x00000001410EEAA0  looks up a value by a pair of protobuf keys: copies both key messages into a pair, asks the
// map for the matching entry and returns the entry's value (+0x48), or 0 when there is none.

extern "C" void* __cdecl memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)

extern void* g_00000001417CBD98[];   // 0x00000001417CBD98
extern const char g_000000014176C5F0[];   // 0x000000014176C5F0

void sub_0000000140A7CCF0(void* pMember);   // 0x0000000140A7CCF0

struct Metadata_1410EEAA0
{
    void* pFields;
    ~Metadata_1410EEAA0()
    {
        sub_0000000140A7CCF0(this);
    }
};

struct MessageBase_1410EEAA0
{
    const void* pVtbl;
    ~MessageBase_1410EEAA0()
    {
        pVtbl = g_000000014176C5F0;
    }
};

struct Message_0000000141175800 : MessageBase_1410EEAA0
{
    Metadata_1410EEAA0 internal_metadata;       // 0x08
    unsigned int has_bits[1];                   // 0x10
    int nCachedSize;                            // 0x14
    unsigned int f_18;                          // 0x18
    unsigned char pad_1C[4];                    // 0x1C

    Message_0000000141175800(const Message_0000000141175800& from)
    {
        pVtbl = g_00000001417CBD98;
        internal_metadata.pFields = 0;
        nCachedSize = 0;
        f_18 = 0;
        memset(has_bits, 0, sizeof(has_bits));
        MergeFrom(from);
    }
    ~Message_0000000141175800()
    {
        pVtbl = g_00000001417CBD98;
    }
    void MergeFrom(const Message_0000000141175800& from);   // 0x0000000141175800
};

struct Key_1410EEAA0
{
    Message_0000000141175800 tFirst;            // 0x00
    Message_0000000141175800 tSecond;           // 0x20

    Key_1410EEAA0(const Message_0000000141175800& tA, const Message_0000000141175800& tB) : tFirst(tA), tSecond(tB) {}
};

struct Entry_1410EEAA0
{
    char aUnk00[0x48];
    unsigned long long nValue;                  // 0x48
};

struct Map_1410EEAA0
{
    Entry_1410EEAA0* Find(const Key_1410EEAA0& tKey);
};

struct Iterator_1410EEAA0
{
    Entry_1410EEAA0* pEntry;
    void* pBucket;
    void* pTable;
};

struct Table_141136C60
{
    Iterator_1410EEAA0 sub_0000000141136C60(const Key_1410EEAA0& tKey);   // 0x0000000141136C60
};

// 0x00000001410EEAA0
unsigned long long sub_00000001410EEAA0(const Message_0000000141175800& tFirst, const Message_0000000141175800& tSecond, Table_141136C60* pTable)
{
    Key_1410EEAA0 tKey(tFirst, tSecond);
    Iterator_1410EEAA0 tFound = pTable->sub_0000000141136C60(tKey);
    return tFound.pEntry ? tFound.pEntry->nValue : 0;
}
