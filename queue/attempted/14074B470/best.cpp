// Generated protobuf ByteSize for a message of 19 int32 fields, one string (field 4) and one uint32
// (field 5): sums the tag and value sizes of the fields that are set, adds the unknown fields' size
// and caches the total.

static __forceinline int VarintSize32(unsigned int n)
{
    if (n < 0x80) return 1;
    if (n < 0x4000) return 2;
    if (n < 0x200000) return 3;
    if (n < 0x10000000) return 4;
    return 5;
}

static __forceinline int Int32Size(int n)
{
    if (n < 0) return 10;
    return VarintSize32(n);
}

struct String_14074B470
{
    const char* pData;                      // 0x00
    unsigned int nLength;                   // 0x08
};

static __forceinline int StringSize(const String_14074B470* pString)
{
    return VarintSize32(pString->nLength) + pString->nLength;
}

struct Node_14074B470
{
    void* p0;
    void* p8;
};

struct Metadata_14074B470
{
    Node_14074B470* pNode;
    int Size();   // 0x0000000140A6CFB0
};

struct Message_14074B470
{
    void* pVtbl;                            // 0x00
    Metadata_14074B470 tMetadata;           // 0x08
    unsigned int nHasBits;                  // 0x10
    int nCachedSize;                        // 0x14
    int n18;                             // 0x18
    int n1C;                             // 0x1C
    String_14074B470* pString;              // 0x20
    int n28;                             // 0x28
    unsigned int n2C;                       // 0x2C
    int n30;                             // 0x30
    int n34;                             // 0x34
    int n38;                             // 0x38
    int n3C;                             // 0x3C
    int n40;                             // 0x40
    int n44;                             // 0x44
    int n48;                             // 0x48
    int n4C;                             // 0x4C
    int n50;                             // 0x50
    int n54;                             // 0x54
    int n58;                             // 0x58
    int n5C;                             // 0x5C
    int n60;                             // 0x60
    int n64;                             // 0x64
    int n68;                             // 0x68

    int ByteSize();
};

// 0x000000014074B470
int Message_14074B470::ByteSize()
{
    int nTotal = 0;
    unsigned int nBits = nHasBits;
    if (nBits & 0xFFu)
    {
        if (nBits & 1)
            nTotal += 1 + Int32Size(n18);
        bool bHas1 = (nBits >> 1) & 1;
        if (bHas1)
            nTotal += 1 + Int32Size(n1C);
        bool bHas2 = (nBits >> 2) & 1;
        if (bHas2)
            nTotal += 1 + Int32Size(n28);
        bool bHas3 = (nBits >> 3) & 1;
        if (bHas3)
            nTotal += 1 + StringSize(pString);
        bool bHas4 = (nBits >> 4) & 1;
        if (bHas4)
            nTotal += 1 + VarintSize32(n2C);
        bool bHas5 = (nBits >> 5) & 1;
        if (bHas5)
            nTotal += 1 + Int32Size(n30);
        bool bHas6 = (nBits >> 6) & 1;
        if (bHas6)
            nTotal += 1 + Int32Size(n34);
        bool bHas7 = (nBits >> 7) & 1;
        if (bHas7)
            nTotal += 1 + Int32Size(n38);
    }
    if (nBits & 0xFF00u)
    {
        bool bHas8 = (nBits >> 8) & 1;
        if (bHas8)
            nTotal += 1 + Int32Size(n3C);
        bool bHas9 = (nBits >> 9) & 1;
        if (bHas9)
            nTotal += 1 + Int32Size(n40);
        bool bHas10 = (nBits >> 10) & 1;
        if (bHas10)
            nTotal += 1 + Int32Size(n44);
        bool bHas11 = (nBits >> 11) & 1;
        if (bHas11)
            nTotal += 1 + Int32Size(n48);
        bool bHas12 = (nBits >> 12) & 1;
        if (bHas12)
            nTotal += 1 + Int32Size(n4C);
        bool bHas13 = (nBits >> 13) & 1;
        if (bHas13)
            nTotal += 1 + Int32Size(n50);
        bool bHas14 = (nBits >> 14) & 1;
        if (bHas14)
            nTotal += 1 + Int32Size(n54);
        bool bHas15 = (nBits >> 15) & 1;
        if (bHas15)
            nTotal += 2 + Int32Size(n58);
    }
    if (nBits & 0xFF0000u)
    {
        bool bHas16 = (nBits >> 16) & 1;
        if (bHas16)
            nTotal += 2 + Int32Size(n5C);
        bool bHas17 = (nBits >> 17) & 1;
        if (bHas17)
            nTotal += 2 + Int32Size(n60);
        bool bHas18 = (nBits >> 18) & 1;
        if (bHas18)
            nTotal += 2 + Int32Size(n64);
        bool bHas19 = (nBits >> 19) & 1;
        if (bHas19)
            nTotal += 2 + Int32Size(n68);
    }
    if (tMetadata.pNode && tMetadata.pNode->p8)
        nTotal += tMetadata.Size();
    nCachedSize = nTotal;
    return nTotal;
}
