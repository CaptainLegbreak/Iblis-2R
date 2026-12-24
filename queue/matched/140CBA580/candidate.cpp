struct String_1400357E0 {char* pData;unsigned long long nSize,nCapacity;char aBuffer[16];};
void sub_000000014005CDB0(String_1400357E0*,const char*,unsigned long long); // 0x000000014005CDB0
struct View_140CBA580
{
    const char* sz;
    unsigned long long nSize;
};

struct __declspec(novtable) StreamBuffer_140CBA580
{
    char* pGetBegin;                        // 0x08
    char* pGet;                             // 0x10
    char* pGetEnd;                          // 0x18
    char* pPutBegin;                        // 0x20
    char* pPut;                             // 0x28
    char* pPutEnd;                          // 0x30

    virtual void Slot0();
    StreamBuffer_140CBA580() : pGetBegin(nullptr), pGet(nullptr), pGetEnd(nullptr), pPutBegin(nullptr), pPut(nullptr), pPutEnd(nullptr) {}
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

struct Text_140CBA580 : String_1400357E0
{
    Text_140CBA580(const View_140CBA580& tView) { sub_000000014005CDB0(this, tView.sz, tView.nSize); }
};

// A stream buffer over an owned string.
struct StringBuffer_140CBA580 : StreamBuffer_140CBA580
{
    Text_140CBA580 tText;                   // 0x38
    unsigned nMode;                         // 0x60

    void Slot0() override;                  // 0x00000001402DD430
    StringBuffer_140CBA580(const View_140CBA580& tView, unsigned nNewMode);
};

// 0x0000000140CBA580
StringBuffer_140CBA580::StringBuffer_140CBA580(const View_140CBA580& tView, unsigned nNewMode)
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
