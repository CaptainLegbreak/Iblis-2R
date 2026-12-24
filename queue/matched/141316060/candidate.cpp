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
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0

struct View_14131A150
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
};
struct String_141316060
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bLocal : 1;
    char aBuffer[16];                       // 0x18

    String_141316060(const char* pText, unsigned long long nLength) { sub_000000014005CDB0((String_1400357E0*)this, pText, nLength); }
    String_141316060(const String_141316060& t) { sub_000000014005CDB0((String_1400357E0*)this, t.pData, t.nSize); }
    ~String_141316060()
    {
        if (!bLocal)
        {
            char* pOld = pData;
            sub_0000000140B3AC60()->Free(pOld);
        }
    }
    char* begin() { return pData; }
    char* end() { return pData + nSize; }
};

struct DynArray;
void sub_000000014005CC40(DynArray* pArray);   // 0x000000014005CC40
struct Strings_141316060
{
    String_141316060* pData;                // 0x00
    unsigned long long nCount;              // 0x08
    unsigned long long nCapacity;           // 0x10

    Strings_141316060() : pData(nullptr), nCount(0), nCapacity(0) {}
    ~Strings_141316060() { sub_000000014005CC40((DynArray*)this); }
    String_141316060* begin() { return pData; }
    String_141316060* end() { return pData + nCount; }
};
struct TextView_141295590;
struct StringArray_14005CB50;
void sub_0000000141295590(const TextView_141295590& tText, StringArray_14005CB50* pPieces, const TextView_141295590& tSeparator);   // 0x0000000141295590
inline void Split_141316060(const void* pText, Strings_141316060& tPieces, const String_141316060& tSeparator)
{
    sub_0000000141295590(*(const TextView_141295590*)pText, (StringArray_14005CB50*)&tPieces, *(const TextView_141295590*)&tSeparator);
}


unsigned long long sub_000000014005F960(const void* pText, unsigned long long nLength);   // 0x000000014005F960
struct Node_140C2E2D0;
struct String_140C2E2D0;
Node_140C2E2D0** sub_0000000140064A60(unsigned long long nIndex, Node_140C2E2D0** ppBucket, const String_140C2E2D0* pKey);   // 0x0000000140064A60

struct String_14007A040
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10
    char aBuffer[16];                       // 0x18

    String_14007A040() {}
    String_14007A040(const String_14007A040& t) { sub_000000014005CDB0((String_1400357E0*)this, t.pData, t.nSize); }
    String_14007A040(const char* pText, unsigned long long nLength) { sub_000000014005CDB0((String_1400357E0*)this, pText, nLength); }
    ~String_14007A040()
    {
        if (nCapacity >= 0)
        {
            char* pOld = pData;
            sub_0000000140B3AC60()->Free(pOld);
        }
    }
    void MoveFrom(String_14007A040& tOther);   // 0x000000014007A040
    char* begin() { return pData; }
    char* end() { return pData + nSize; }
};
struct Address_1412BF430
{
    int nKind;                              // 0x00
    char a04[4];
    String_14007A040 tHost;                 // 0x08
    int n30;                                // 0x30
    unsigned short nPort;                   // 0x34

    Address_1412BF430& operator=(Address_1412BF430&& t)
    {
        nKind = t.nKind;
        tHost.MoveFrom(t.tHost);
        n30 = t.n30;
        nPort = t.nPort;
        return *this;
    }
};
Address_1412BF430 sub_00000001412BF430(const TextView_141295590* pText);   // 0x00000001412BF430

struct HeaderNode_141316060
{
    HeaderNode_141316060* pNext;            // 0x00
    String_141316060 tName;                 // 0x08
    String_141316060 tValue;                // 0x30
};
struct Request_141316060
{
    char a00[0x78];
    Address_1412BF430 tAddress;             // 0x78
    char aB0[0x20];
    unsigned long long nHeaderBuckets;      // 0xD0
    HeaderNode_141316060** ppHeaders;       // 0xD8

    HeaderNode_141316060* FindHeader(const String_14007A040& tName) const
    {
        HeaderNode_141316060** ppBuckets = ppHeaders;
        if (!ppBuckets)
            return nullptr;
        const unsigned long long nIndex = (nHeaderBuckets - 1) & sub_000000014005F960(tName.pData, tName.nSize);
        // the function ignores its first argument; what the original passes isn't known
        return *(HeaderNode_141316060**)sub_0000000140064A60(0, (Node_140C2E2D0**)&ppBuckets[nIndex], (const String_140C2E2D0*)&tName);
    }
    // The header with that name (any case), or the text to use without one.
    String_141316060 Header(String_14007A040 tName, const String_141316060& tWithout) const
    {
        for (char& c : tName)
            c = (char)tolower((unsigned char)c);
        HeaderNode_141316060* pNode = FindHeader(tName);
        if (pNode)
            return pNode->tValue;
        return tWithout;
    }
};
struct IConnection_141316060
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual Address_1412BF430 GetAddress();
};
struct SharedRef_1413157B0
{
    IConnection_141316060* pObject;         // 0x00
    void* pRep;                             // 0x08
};
struct Session_1413157B0
{
    char a00[0x68];
    Request_141316060* pRequest;            // 0x68

    void sub_0000000141316060(const SharedRef_1413157B0& tConnection);
};

// 0x0000000141316060
void Session_1413157B0::sub_0000000141316060(const SharedRef_1413157B0& tConnection)
{
    String_141316060 tForwarded = pRequest->Header(String_14007A040("X-Forwarded-For", 15), String_141316060("", 0));
    if (tForwarded.nSize == 0)
    {
        pRequest->tAddress = tConnection.pObject->GetAddress();
    }
    else
    {
        Strings_141316060 tParts;
        Split_141316060(&tForwarded, tParts, String_141316060(",", 1));
        pRequest->tAddress = sub_00000001412BF430((const TextView_141295590*)&tParts.pData[0]);
    }
}
