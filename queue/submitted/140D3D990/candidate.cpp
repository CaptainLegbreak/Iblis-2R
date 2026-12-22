struct String_140035890 {char* pData;unsigned long long nSize,nCapacity;char aBuffer[16];};
void sub_000000014005CDA0(String_140035890*,const char*,unsigned long long); // 0x000000014005CDA0
struct View_140D3D990
{
    const char* sz;
    unsigned long long nSize;
};

struct __declspec(novtable) StreamBuffer_140D3D990
{
    char* pGetBegin;                        // 0x08
    char* pGet;                             // 0x10
    char* pGetEnd;                          // 0x18
    char* pPutBegin;                        // 0x20
    char* pPut;                             // 0x28
    char* pPutEnd;                          // 0x30

    virtual void Slot0();
    StreamBuffer_140D3D990() : pGetBegin(nullptr), pGet(nullptr), pGetEnd(nullptr), pPutBegin(nullptr), pPut(nullptr), pPutEnd(nullptr) {}
    void setg(char* pBegin, char* pNext, char* pEnd)
    {
        pGetEnd = pEnd;
        pGet = pNext;
        pGetBegin = pBegin;
    }
    void setp(char* pBegin, char* pEnd)
    {
        pPutBegin = pBegin;
        pPut = pBegin;
        pPutEnd = pEnd;
    }
};

struct Text_140D3D990 : String_140035890
{
    Text_140D3D990(const View_140D3D990& tView) { sub_000000014005CDA0(this, tView.sz, tView.nSize); }
};

// A stream buffer over an owned string.
struct StringBuffer_140D3D990 : StreamBuffer_140D3D990
{
    Text_140D3D990 tText;                   // 0x38
    unsigned nMode;                         // 0x60

    void Slot0() override;                  // 0x0000000140326920
    StringBuffer_140D3D990(const View_140D3D990& tView, unsigned nNewMode);
};

// 0x0000000140D3D990
StringBuffer_140D3D990::StringBuffer_140D3D990(const View_140D3D990& tView, unsigned nNewMode)
    : tText(tView), nMode(nNewMode)
{
    if (nNewMode & 8)
        setg(tText.pData, tText.pData, tText.pData + tText.nSize);
    else
        setg(nullptr, nullptr, nullptr);
    if (nNewMode & 16)
        setp(tText.pData, tText.pData + (tText.nCapacity & 0x7fffffffffffffffull));
    else
        setp(nullptr, nullptr);
}
