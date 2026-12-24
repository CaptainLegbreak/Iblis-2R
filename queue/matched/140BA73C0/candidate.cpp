struct JsonValue
{
    union
    {
        struct
        {
            unsigned int nUint;
            unsigned int nHigh;
            unsigned long long nPointer;    // 0x08
        } n;
        struct
        {
            unsigned short aPad[7];
            unsigned short nFlags;          // 0x0E
        };
    };

    bool IsUint() const { return (nFlags >> 6) & 1; }
};
struct JsonMember
{
    JsonValue name;                         // 0x00
    JsonValue value;                        // 0x10
};
struct MemberIterator_140066420
{
    JsonMember* pMember;

    MemberIterator_140066420() {}
    MemberIterator_140066420(const MemberIterator_140066420& o) : pMember(o.pMember) {}
    explicit MemberIterator_140066420(JsonMember* p) : pMember(p) {}
    bool operator!=(MemberIterator_140066420 tOther) const { return pMember != tOther.pMember; }
    JsonMember* operator->() const { return pMember; }
};
struct Object_140066420
{
    unsigned int nCount;                    // 0x00
    unsigned int nCapacity;                 // 0x04
    unsigned long long nMembers;            // 0x08 (low 48 bits)

    JsonMember* GetMembers() const { return (JsonMember*)(nMembers & 0xFFFFFFFFFFFFull); }
    MemberIterator_140066420 MemberEnd() { return MemberIterator_140066420(GetMembers() + nCount); }
    JsonMember** FindMember(JsonMember** ppOut, const char* pName);   // 0x0000000140066420
};

// RapidJSON's stream over a buffer, and the one that skips a UTF-8 byte order mark on top of it.
struct MemoryStream
{
    const char* pSource;                    // 0x00
    const char* pBegin;                     // 0x08
    const char* pEnd;                       // 0x10
    unsigned long long nSize;               // 0x18

    MemoryStream(const char* p, unsigned long long n) : pSource(p), pBegin(p), pEnd(p + n), nSize(n) {}
    char Peek() const { return pSource == pEnd ? '\0' : *pSource; }
    char Take() { return pSource == pEnd ? '\0' : *pSource++; }
};
struct EncodedInputStream
{
    MemoryStream& tStream;                  // 0x00

    EncodedInputStream(MemoryStream& t) : tStream(t)
    {
        if (static_cast<unsigned char>(tStream.Peek()) == 0xEF)
            tStream.Take();
        if (static_cast<unsigned char>(tStream.Peek()) == 0xBB)
            tStream.Take();
        if (static_cast<unsigned char>(tStream.Peek()) == 0xBF)
            tStream.Take();
    }
};

struct Member_0000000140064AF0
{
    ~Member_0000000140064AF0();   // 0x0000000140064AF0
    char aData[0x30];
};
struct Document_14047EE90 : Object_140066420
{
    char aUnk10[0x10];                      // 0x10
    Member_0000000140064AF0 tStack;         // 0x20
    int nParseError;                        // 0x50
    unsigned long long nErrorOffset;        // 0x58

    Document_14047EE90();   // 0x0000000140063E90
    ~Document_14047EE90() { Clear(); }
    void Clear();   // 0x0000000140064970
    Document_14047EE90& ParseStream(EncodedInputStream& tInput);   // 0x000000014047EE90
    bool HasParseError() const { return nParseError != 0; }
};

struct Asset_140BA73C0
{
    char aUnk000[0x120];
    const char* pData;                      // 0x120
    unsigned long long nDataSize;           // 0x128
    char aUnk130[0x540 - 0x130];
};
struct Library_140BA73C0
{
    char aUnk000[0x3B0];
    Asset_140BA73C0* pAssets;               // 0x3B0
    unsigned long long nAssets;             // 0x3B8
    char aUnk3C0[0xABD1 - 0x3C0];
    bool bABD1;                             // 0xABD1

    bool CheckFlags();
};

// Looks for an asset whose flags have bit 6, in its JSON header or, in a short one, in the byte at 0x1A.
// 0x0000000140BA73C0
bool Library_140BA73C0::CheckFlags()
{
    bool bFound = false;
    Asset_140BA73C0* pEnd = pAssets + nAssets;
    for (Asset_140BA73C0* p = pAssets; p != pEnd; ++p)
    {
        unsigned short nFlags = 0;
        if (p->nDataSize > 0x32)
        {
            Document_14047EE90 tDocument;
            const char* const pText = p->pData;
            const unsigned long long nText = p->nDataSize;
            MemoryStream tMemory(pText, nText);
            EncodedInputStream tInput(tMemory);
            tDocument.ParseStream(tInput);
            if (!tDocument.HasParseError())
            {
                JsonMember* pFound;
                MemberIterator_140066420 tMember(*tDocument.FindMember(&pFound, "charflags"));
                if (tMember != tDocument.MemberEnd())
                    nFlags = !tMember->value.IsUint() ? 0 : static_cast<unsigned short>(tMember->value.n.nUint);
            }
        }
        else
            nFlags = static_cast<unsigned char>(p->pData[0x1A]);
        if (nFlags & 0x40)
        {
            bABD1 = true;
            bFound = true;
            break;
        }
    }
    return bFound;
}
