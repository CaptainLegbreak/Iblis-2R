// iblis: std:c++17
// Works out who a web request comes from: the first address of its X-Forwarded-For header, or the address of the
// connection when there is none, and keeps it in the request.
extern "C" int tolower(int c);

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct String_140035890;
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0

struct View_1413A8E90
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
};
struct String_1413A4DA0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bLocal : 1;
    char aBuffer[16];                       // 0x18

    String_1413A4DA0(const char* pText, unsigned long long nLength) { sub_000000014005CDA0((String_140035890*)this, pText, nLength); }
    String_1413A4DA0(const String_1413A4DA0& t) { sub_000000014005CDA0((String_140035890*)this, t.pData, t.nSize); }
    ~String_1413A4DA0()
    {
        if (!bLocal)
        {
            char* pOld = pData;
            sub_0000000140BB4BD0()->Free(pOld);
        }
    }
    char* begin() { return pData; }
    char* end() { return pData + nSize; }
};

struct DynArray;
void sub_000000014005CC30(DynArray* pArray);   // 0x000000014005CC30
struct Strings_1413A4DA0
{
    String_1413A4DA0* pData;                // 0x00
    unsigned long long nCount;              // 0x08
    unsigned long long nCapacity;           // 0x10

    Strings_1413A4DA0() : pData(nullptr), nCount(0), nCapacity(0) {}
    ~Strings_1413A4DA0() { sub_000000014005CC30((DynArray*)this); }
    String_1413A4DA0* begin() { return pData; }
    String_1413A4DA0* end() { return pData + nCount; }
};
struct TextView_14131BB40;
struct StringArray_14005CB40;
void sub_000000014131BB40(const TextView_14131BB40& tText, StringArray_14005CB40* pPieces, const TextView_14131BB40& tSeparator);   // 0x000000014131BB40
inline void Split_1413A4DA0(const void* pText, Strings_1413A4DA0& tPieces, const String_1413A4DA0& tSeparator)
{
    sub_000000014131BB40(*(const TextView_14131BB40*)pText, (StringArray_14005CB40*)&tPieces, *(const TextView_14131BB40*)&tSeparator);
}


unsigned long long sub_0000000140064860(const void* pText, unsigned long long nLength);   // 0x0000000140064860
struct Node_140CA9E50;
struct String_140CA9E50;
Node_140CA9E50** sub_0000000140069FB0(unsigned long long nIndex, Node_140CA9E50** ppBucket, const String_140CA9E50* pKey);   // 0x0000000140069FB0

struct String_140088E90
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10
    char aBuffer[16];                       // 0x18

    String_140088E90() {}
    String_140088E90(const String_140088E90& t) { sub_000000014005CDA0((String_140035890*)this, t.pData, t.nSize); }
    String_140088E90(const char* pText, unsigned long long nLength) { sub_000000014005CDA0((String_140035890*)this, pText, nLength); }
    ~String_140088E90()
    {
        if (nCapacity >= 0)
        {
            char* pOld = pData;
            sub_0000000140BB4BD0()->Free(pOld);
        }
    }
    void MoveFrom(String_140088E90& tOther);   // 0x0000000140088E90
    char* begin() { return pData; }
    char* end() { return pData + nSize; }
};
struct Address_141346120
{
    int nKind;                              // 0x00
    char a04[4];
    String_140088E90 tHost;                 // 0x08
    int n30;                                // 0x30
    unsigned short nPort;                   // 0x34

    Address_141346120& operator=(Address_141346120&& t)
    {
        nKind = t.nKind;
        tHost.MoveFrom(t.tHost);
        n30 = t.n30;
        nPort = t.nPort;
        return *this;
    }
};
Address_141346120 sub_0000000141346120(const TextView_14131BB40* pText);   // 0x0000000141346120

struct HeaderNode_1413A4DA0
{
    HeaderNode_1413A4DA0* pNext;            // 0x00
    String_1413A4DA0 tName;                 // 0x08
    String_1413A4DA0 tValue;                // 0x30
};
struct Request_1413A4DA0
{
    char a00[0x78];
    Address_141346120 tAddress;             // 0x78
    char aB0[0x20];
    unsigned long long nHeaderBuckets;      // 0xD0
    HeaderNode_1413A4DA0** ppHeaders;       // 0xD8

    HeaderNode_1413A4DA0* FindHeader(const String_140088E90& tName) const
    {
        HeaderNode_1413A4DA0** ppBuckets = ppHeaders;
        if (!ppBuckets)
            return nullptr;
        const unsigned long long nIndex = (nHeaderBuckets - 1) & sub_0000000140064860(tName.pData, tName.nSize);
        // the function ignores its first argument; what the original passes isn't known
        return *(HeaderNode_1413A4DA0**)sub_0000000140069FB0(0, (Node_140CA9E50**)&ppBuckets[nIndex], (const String_140CA9E50*)&tName);
    }
    // The header with that name (any case), or the text to use without one.
    String_1413A4DA0 Header(String_140088E90 tName, const String_1413A4DA0& tWithout) const
    {
        for (char& c : tName)
            c = (char)tolower((unsigned char)c);
        HeaderNode_1413A4DA0* pNode = FindHeader(tName);
        if (pNode)
            return pNode->tValue;
        return tWithout;
    }
};
struct IConnection_1413A4DA0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual Address_141346120 GetAddress();
};
struct SharedRef_1413A44F0
{
    IConnection_1413A4DA0* pObject;         // 0x00
    void* pRep;                             // 0x08
};
struct Session_1413A44F0
{
    char a00[0x68];
    Request_1413A4DA0* pRequest;            // 0x68

    void sub_00000001413A4DA0(const SharedRef_1413A44F0& tConnection);
};

// 0x00000001413A4DA0
void Session_1413A44F0::sub_00000001413A4DA0(const SharedRef_1413A44F0& tConnection)
{
    String_1413A4DA0 tForwarded = pRequest->Header(String_140088E90("X-Forwarded-For", 15), String_1413A4DA0("", 0));
    if (tForwarded.nSize == 0)
    {
        pRequest->tAddress = tConnection.pObject->GetAddress();
    }
    else
    {
        Strings_1413A4DA0 tParts;
        Split_1413A4DA0(&tForwarded, tParts, String_1413A4DA0(",", 1));
        pRequest->tAddress = sub_0000000141346120((const TextView_14131BB40*)&tParts.pData[0]);
    }
}
