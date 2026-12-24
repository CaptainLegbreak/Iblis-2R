// iblis: std:c++17
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0

struct String_1400357E0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10  top bit: pData is the local buffer
    char aBuffer[16];                       // 0x18

    String_1400357E0() { nSize = 0; pData = aBuffer; nCapacity = 0x800000000000000F; pData[0] = 0; }
    String_1400357E0(const char* pText, unsigned long long nLength) { sub_000000014005CDB0(this, pText, nLength); }
    String_1400357E0(const String_1400357E0& t) { sub_000000014005CDB0(this, t.pData, t.nSize); }
    String_1400357E0& assign(const char* pText, unsigned long long nLength);   // 0x00000001400648B0
    ~String_1400357E0()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            char* p = pData;
            sub_0000000140B3AC60()->Free(p);
        }
    }
};

struct Table_1412FC250
{
    unsigned long long nBuckets;            // 0x00
    void* ppBuckets;                        // 0x08
    unsigned long long nCount;              // 0x10
    float fMaxLoad;                         // 0x18

    Table_1412FC250() { nBuckets = 8; nCount = 0; ppBuckets = nullptr; fMaxLoad = 1.0f; }
};
struct Map_140084B00;
void sub_0000000140084B00(Map_140084B00* pMap);   // 0x0000000140084B00
struct String_1400844F0;
struct Map_1400844F0;
struct String_140C2E2D0;
String_1400844F0* sub_00000001400844F0(Map_1400844F0* pMap, const String_140C2E2D0* pKey);   // 0x00000001400844F0
struct Headers_1412FC250 : Table_1412FC250
{
    ~Headers_1412FC250() { sub_0000000140084B00(reinterpret_cast<Map_140084B00*>(this)); }
};
struct Map_1413144C0;
struct Response_1413144C0
{
    char unk0x00[0x20];
    bool bHeadersSent;                      // 0x20

    void SendHeaders(int nStatus, Map_1413144C0* pHeaders);   // 0x00000001413144C0
    __forceinline void Fail(int nStatus, const String_1400357E0& tText);
    __forceinline void Write(const String_1400357E0& tText);
};
struct Stream_1413147B0;
void sub_0000000141314650(Stream_1413147B0* pObject, void* pArg, int nKind);   // 0x0000000141314650
struct Object_141314650;
struct Range_1413146C0;
void sub_00000001413146C0(Object_141314650* pObject, Range_1413146C0* pRange);   // 0x00000001413146C0
struct Owner_141314730;
void sub_0000000141314730(Owner_141314730* pOwner);   // 0x0000000141314730
void sub_00000001413147B0(Object_141314650* pThis, const char* pText, unsigned long long nLength);   // 0x00000001413147B0
inline void Response_1413144C0::Fail(int nStatus, const String_1400357E0& tText)
{
    {
        Headers_1412FC250 t;
        SendHeaders(nStatus, reinterpret_cast<Map_1413144C0*>(&t));
    }
    sub_00000001413146C0(reinterpret_cast<Object_141314650*>(this), reinterpret_cast<Range_1413146C0*>(const_cast<String_1400357E0*>(&tText)));
}
inline void Response_1413144C0::Write(const String_1400357E0& tText)
{
    if (!bHeadersSent)
    {
        Headers_1412FC250 t;
        SendHeaders(200, reinterpret_cast<Map_1413144C0*>(&t));
    }
    sub_00000001413147B0(reinterpret_cast<Object_141314650*>(this), tText.pData, tText.nSize);
}
struct Header_1412FC250
{
    char unk0x00[0x38];
    String_1400357E0* pName;                // 0x38
    String_1400357E0* pValue;               // 0x40
};
struct HeaderIterator_1412FC250
{
    Header_1412FC250** pp;

    const Header_1412FC250& operator*() const { return **pp; }
    HeaderIterator_1412FC250& operator++() { ++pp; return *this; }
    bool operator!=(const HeaderIterator_1412FC250& t) const { return pp != t.pp; }
};
struct Reply_1412FC250
{
    char unk0x00[0x38];
    Header_1412FC250** ppHeaders;          // 0x38
    int nHeaders;                           // 0x40
    HeaderIterator_1412FC250 begin() const { return HeaderIterator_1412FC250{ppHeaders}; }
    HeaderIterator_1412FC250 end() const { return HeaderIterator_1412FC250{ppHeaders + nHeaders}; }
    char unk0x44[0xC];
    String_1400357E0* pBody;                // 0x50
};
struct Status_1412FC250
{
    int nKind;                              // 0x00
    int nCode;                              // 0x04
};
struct Closure_1412FC250
{
    Response_1413144C0* pResponse;          // 0x00
};

// Answers a web request with what the call gave: the reply's headers and body, its own status, or an error.
// 0x00000001412FC250
void sub_00000001412FC250(Closure_1412FC250* pClosure, const Status_1412FC250& tStatus, Reply_1412FC250* pReply)
{
    if (tStatus.nKind == 0 && tStatus.nCode == 0)
    {
        Headers_1412FC250 tHeaders;
        for (const Header_1412FC250& t : *pReply)
        {
            const String_1400357E0& tValue = *t.pValue;
            reinterpret_cast<String_1400357E0*>(sub_00000001400844F0(reinterpret_cast<Map_1400844F0*>(&tHeaders), reinterpret_cast<const String_140C2E2D0*>(t.pName)))->assign(tValue.pData, tValue.nSize);
        }
        pClosure->pResponse->SendHeaders(200, reinterpret_cast<Map_1413144C0*>(&tHeaders));
        pClosure->pResponse->Write(*pReply->pBody);
        sub_0000000141314730(reinterpret_cast<Owner_141314730*>(pClosure->pResponse));
    }
    else if (tStatus.nKind == 11)
        sub_0000000141314650(reinterpret_cast<Stream_1413147B0*>(pClosure->pResponse), pReply->pBody, tStatus.nCode);
    else if (tStatus.nKind == 6 && tStatus.nCode == 8)
        pClosure->pResponse->Fail(429, String_1400357E0("Rate Limited", 12));
    else
        pClosure->pResponse->Fail(500, String_1400357E0("Internal Server Error", 21));
}
