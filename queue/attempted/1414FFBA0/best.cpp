struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
struct String_140035890;
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0

struct String_1414FFBA0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bLocal : 1;
    char aBuffer[16];                       // 0x18

    String_1414FFBA0()
    {
        pData = aBuffer;
        nSize = 0;
        nCapacity = 15;
        bLocal = 1;
        aBuffer[0] = 0;
    }
    String_1414FFBA0(const char* pText, unsigned long long nLength) { sub_000000014005CDA0((String_140035890*)this, pText, nLength); }
    String_1414FFBA0(const String_1414FFBA0& tOther) { sub_000000014005CDA0((String_140035890*)this, tOther.pData, tOther.nSize); }
    ~String_1414FFBA0()
    {
        if (!bLocal)
        {
            char* p = pData;
            sub_0000000140BB4BD0()->Free(p);
        }
    }
};

struct Header_1414FFBA0
{
    char pad00[0x30];
    String_1414FFBA0 tValue;                // 0x30
};

struct Iterator_1414F8C80
{
    Header_1414FFBA0* pNode;
};
struct Headers_1414F8C80
{
    char aData[1];
    Iterator_1414F8C80 find(const String_1414FFBA0& tKey);   // 0x00000001414F8C80
};

struct Response_1414FFBA0
{
    char pad00[0x58];
    char tHeaders[1];                       // 0x58
};

// Returns the response's "Etag" header value, or an empty string when it has none.
// 0x00000001414FFBA0
String_1414FFBA0 sub_00000001414FFBA0(Response_1414FFBA0* pResponse)
{
    Iterator_1414F8C80 tIt = ((Headers_1414F8C80*)pResponse->tHeaders)->find(String_1414FFBA0("Etag", 4));
    return tIt.pNode ? tIt.pNode->tValue : String_1414FFBA0();
}
