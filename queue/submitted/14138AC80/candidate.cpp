// iblis: std:c++17
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct String_140035890;
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0

struct String_140035890
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10  top bit: pData is the local buffer
    char aBuffer[16];                       // 0x18

    String_140035890() { nSize = 0; pData = aBuffer; nCapacity = 0x800000000000000F; pData[0] = 0; }
    String_140035890(const char* pText, unsigned long long nLength) { sub_000000014005CDA0(this, pText, nLength); }
    String_140035890(const String_140035890& t) { sub_000000014005CDA0(this, t.pData, t.nSize); }
    String_140035890& assign(const char* pText, unsigned long long nLength);   // 0x0000000140069E00
    ~String_140035890()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            char* p = pData;
            sub_0000000140BB4BD0()->Free(p);
        }
    }
};

struct Table_14138AC80
{
    unsigned long long nBuckets;            // 0x00
    void* ppBuckets;                        // 0x08
    unsigned long long nCount;              // 0x10
    float fMaxLoad;                         // 0x18

    Table_14138AC80() { nBuckets = 8; nCount = 0; ppBuckets = nullptr; fMaxLoad = 1.0f; }
};
struct Map_140095510;
void sub_0000000140095510(Map_140095510* pMap);   // 0x0000000140095510
struct String_140095090;
struct Map_140095090;
struct String_140CA9E50;
String_140095090* sub_0000000140095090(Map_140095090* pMap, const String_140CA9E50* pKey);   // 0x0000000140095090
struct Headers_14138AC80 : Table_14138AC80
{
    ~Headers_14138AC80() { sub_0000000140095510(reinterpret_cast<Map_140095510*>(this)); }
};
struct Map_1413A3200;
struct Response_1413A3200
{
    char unk0x00[0x20];
    bool bHeadersSent;                      // 0x20

    void SendHeaders(int nStatus, Map_1413A3200* pHeaders);   // 0x00000001413A3200
    __forceinline void Fail(int nStatus, const String_140035890& tText);
    __forceinline void Write(const String_140035890& tText);
};
struct Stream_1413A34F0;
void sub_00000001413A3390(Stream_1413A34F0* pObject, void* pArg, int nKind);   // 0x00000001413A3390
struct Object_1413A3390;
struct Range_1413A3400;
void sub_00000001413A3400(Object_1413A3390* pObject, Range_1413A3400* pRange);   // 0x00000001413A3400
struct Owner_1413A3470;
void sub_00000001413A3470(Owner_1413A3470* pOwner);   // 0x00000001413A3470
void sub_00000001413A34F0(Object_1413A3390* pThis, const char* pText, unsigned long long nLength);   // 0x00000001413A34F0
inline void Response_1413A3200::Fail(int nStatus, const String_140035890& tText)
{
    {
        Headers_14138AC80 t;
        SendHeaders(nStatus, reinterpret_cast<Map_1413A3200*>(&t));
    }
    sub_00000001413A3400(reinterpret_cast<Object_1413A3390*>(this), reinterpret_cast<Range_1413A3400*>(const_cast<String_140035890*>(&tText)));
}
inline void Response_1413A3200::Write(const String_140035890& tText)
{
    if (!bHeadersSent)
    {
        Headers_14138AC80 t;
        SendHeaders(200, reinterpret_cast<Map_1413A3200*>(&t));
    }
    sub_00000001413A34F0(reinterpret_cast<Object_1413A3390*>(this), tText.pData, tText.nSize);
}
struct Header_14138AC80
{
    char unk0x00[0x38];
    String_140035890* pName;                // 0x38
    String_140035890* pValue;               // 0x40
};
struct HeaderIterator_14138AC80
{
    Header_14138AC80** pp;

    const Header_14138AC80& operator*() const { return **pp; }
    HeaderIterator_14138AC80& operator++() { ++pp; return *this; }
    bool operator!=(const HeaderIterator_14138AC80& t) const { return pp != t.pp; }
};
struct Reply_14138AC80
{
    char unk0x00[0x38];
    Header_14138AC80** ppHeaders;          // 0x38
    int nHeaders;                           // 0x40
    HeaderIterator_14138AC80 begin() const { return HeaderIterator_14138AC80{ppHeaders}; }
    HeaderIterator_14138AC80 end() const { return HeaderIterator_14138AC80{ppHeaders + nHeaders}; }
    char unk0x44[0xC];
    String_140035890* pBody;                // 0x50
};
struct Status_14138AC80
{
    int nKind;                              // 0x00
    int nCode;                              // 0x04
};
struct Closure_14138AC80
{
    Response_1413A3200* pResponse;          // 0x00
};

// Answers a web request with what the call gave: the reply's headers and body, its own status, or an error.
// 0x000000014138AC80
void sub_000000014138AC80(Closure_14138AC80* pClosure, const Status_14138AC80& tStatus, Reply_14138AC80* pReply)
{
    if (tStatus.nKind == 0 && tStatus.nCode == 0)
    {
        Headers_14138AC80 tHeaders;
        for (const Header_14138AC80& t : *pReply)
        {
            const String_140035890& tValue = *t.pValue;
            reinterpret_cast<String_140035890*>(sub_0000000140095090(reinterpret_cast<Map_140095090*>(&tHeaders), reinterpret_cast<const String_140CA9E50*>(t.pName)))->assign(tValue.pData, tValue.nSize);
        }
        pClosure->pResponse->SendHeaders(200, reinterpret_cast<Map_1413A3200*>(&tHeaders));
        pClosure->pResponse->Write(*pReply->pBody);
        sub_00000001413A3470(reinterpret_cast<Owner_1413A3470*>(pClosure->pResponse));
    }
    else if (tStatus.nKind == 11)
        sub_00000001413A3390(reinterpret_cast<Stream_1413A34F0*>(pClosure->pResponse), pReply->pBody, tStatus.nCode);
    else if (tStatus.nKind == 6 && tStatus.nCode == 8)
        pClosure->pResponse->Fail(429, String_140035890("Rate Limited", 12));
    else
        pClosure->pResponse->Fail(500, String_140035890("Internal Server Error", 21));
}
