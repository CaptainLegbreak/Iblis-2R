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

struct String_141335DA0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10  top bit: pData is the local buffer
    char aBuffer[16];                       // 0x18

    String_141335DA0(const String_141335DA0& t) { sub_000000014005CDA0(reinterpret_cast<String_140035890*>(this), t.pData, t.nSize); }
    ~String_141335DA0()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            char* p = pData;
            sub_0000000140BB4BD0()->Free(p);
        }
    }
};
struct sub_0000000140326C60_Stream;
sub_0000000140326C60_Stream* sub_0000000140326C60(sub_0000000140326C60_Stream* pThis, const char* pData, long long nCount);   // 0x0000000140326C60
sub_0000000140326C60_Stream* sub_0000000141128F40(sub_0000000140326C60_Stream* pStream, int nValue);   // 0x0000000141128F40
// iblis: differs the others declare it as void(void*,int), this function needs the members
sub_0000000140326C60_Stream* sub_0000000141335C20(sub_0000000140326C60_Stream* pStream, int nResult);   // 0x0000000141335C20

struct Header_141335DA0
{
    String_141335DA0 tName;                         // 0x00
    String_141335DA0 tValue;                        // 0x28
};
struct Node_141335DA0
{
    Node_141335DA0* pNext;                          // 0x00
    Header_141335DA0 tHeader;                       // 0x08
};
struct Iterator_141335DA0
{
    Node_141335DA0* pNode;                          // 0x00
    Node_141335DA0** ppBucket;                      // 0x08
    Node_141335DA0** ppEnd;                         // 0x10

    Iterator_141335DA0(Node_141335DA0* p, Node_141335DA0** ppB, Node_141335DA0** ppE) : pNode(p), ppBucket(ppB), ppEnd(ppE) {}
    const Header_141335DA0& operator*() const { return pNode->tHeader; }
    bool operator!=(const Iterator_141335DA0& t) const { return pNode != t.pNode; }
    Iterator_141335DA0& operator++()
    {
        if (pNode)
            pNode = pNode->pNext;
        if (!pNode)
            NextBucket();
        return *this;
    }
    void NextBucket()
    {
        for (++ppBucket; ppBucket < ppEnd; ++ppBucket)
        {
            pNode = *ppBucket;
            if (pNode)
                break;
        }
    }
};
struct Map_141335DA0
{
    unsigned long long nBuckets;            // 0x00
    Node_141335DA0** ppBuckets;                     // 0x08
    unsigned long long nCount;              // 0x10
    float fMaxLoad;                         // 0x18

    Iterator_141335DA0 begin() const
    {
        if (ppBuckets)
        {
            Iterator_141335DA0 t(*ppBuckets, ppBuckets, ppBuckets + nBuckets);
        if (!t.pNode)
            t.NextBucket();
        return t;
        }
        return end();
    }
    Iterator_141335DA0 end() const { return Iterator_141335DA0(nullptr, ppBuckets + nBuckets, ppBuckets + nBuckets); }
};
struct Response_141335DA0
{
    String_141335DA0 tBody;                         // 0x00
    Map_141335DA0 tHeaders;                         // 0x28
    int nStatus;                            // 0x48
    int nResult;                            // 0x4C
};
template <int N> inline sub_0000000140326C60_Stream* Write_141335DA0(sub_0000000140326C60_Stream* pStream, const char (&szText)[N]) { return sub_0000000140326C60(pStream, szText, N - 1); }
inline sub_0000000140326C60_Stream* Write_141335DA0(sub_0000000140326C60_Stream* pStream, const String_141335DA0& tText) { return sub_0000000140326C60(pStream, tText.pData, tText.nSize); }

// Writes a download's answer to the stream: result, status, headers and body.
// 0x0000000141335DA0
void sub_0000000141335DA0(sub_0000000140326C60_Stream* pStream, const Response_141335DA0& tResponse)
{
    Write_141335DA0(sub_0000000141128F40(Write_141335DA0(sub_0000000141335C20(Write_141335DA0(pStream, "\nResult: "), tResponse.nResult), "\nStatus: "), tResponse.nStatus), "\nHeaders: ");
    for (const Header_141335DA0 tHeader : tResponse.tHeaders)
        Write_141335DA0(Write_141335DA0(Write_141335DA0(Write_141335DA0(pStream, "\n  "), tHeader.tName), ": "), tHeader.tValue);
    Write_141335DA0(Write_141335DA0(Write_141335DA0(pStream, "\nBody: "), tResponse.tBody), "\n");
}
