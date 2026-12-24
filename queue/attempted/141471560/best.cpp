struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0

struct String_141471560
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bLocal : 1;
    char aBuffer[16];                       // 0x18

    String_141471560()
    {
        pData = aBuffer;
        nSize = 0;
        nCapacity = 15;
        bLocal = 1;
        aBuffer[0] = 0;
    }
    String_141471560(const char* pText, unsigned long long nLength) { sub_000000014005CDB0((String_1400357E0*)this, pText, nLength); }
    String_141471560(const String_141471560& tOther) { sub_000000014005CDB0((String_1400357E0*)this, tOther.pData, tOther.nSize); }
    ~String_141471560()
    {
        if (!bLocal)
        {
            char* p = pData;
            sub_0000000140B3AC60()->Free(p);
        }
    }
};

struct Header_141471560
{
    char pad00[0x30];
    String_141471560 tValue;                // 0x30
};

struct Iterator_14146A650
{
    Header_141471560* pNode;
};
struct Headers_14146A650
{
    char aData[1];
    Iterator_14146A650 find(const String_141471560& tKey);   // 0x000000014146A650
};

struct Response_141471560
{
    char pad00[0x58];
    char tHeaders[1];                       // 0x58
};

// Returns the response's "Etag" header value, or an empty string when it has none.
// 0x0000000141471560
String_141471560 sub_0000000141471560(Response_141471560* pResponse)
{
    Iterator_14146A650 tIt = ((Headers_14146A650*)pResponse->tHeaders)->find(String_141471560("Etag", 4));
    return tIt.pNode ? tIt.pNode->tValue : String_141471560();
}
