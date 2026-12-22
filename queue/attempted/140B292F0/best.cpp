// iblis: eh:sc
struct String_140035890;
void sub_000000014005CEC0(String_140035890* pString, unsigned long long nLength);   // 0x000000014005CEC0
extern "C" void* __cdecl memcpy(void* pDest, const void* pSrc, unsigned long long nSize);
#pragma intrinsic(memcpy)

struct StringView_140B292F0
{
    const char* pText;              // 0x00
    unsigned long long nLength;     // 0x08

    StringView_140B292F0(const StringView_140B292F0& t) : pText(t.pText), nLength(t.nLength) {}
};

struct String_140035890
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10  top bit: pData is the local buffer
    char aBuffer[16];
    String_140035890(unsigned long long nLocal) : nSize(0)
    {
        pData = aBuffer;
        pData[0] = 0;
        nCapacity = nLocal;
    }
    ~String_140035890();            // 0x000000014005CBF0
    void Assign(StringView_140B292F0 tV)
    {
        const char* pText = tV.pText;
        unsigned long long nLength = tV.nLength;
        sub_000000014005CEC0(this, nLength);
        if (nLength != 0)
            memcpy(pData, pText, nLength);
        pData[nLength] = 0;
        nSize = nLength;
    }
};
struct PathString_140B292F0 : String_140035890
{
    char aRest[0x104 - 16];
    PathString_140B292F0(StringView_140B292F0 tV) : String_140035890(0x8000000000000103) { Assign(tV); }
};
struct IFile_140B292F0 { virtual void Slot0(); // 0x0000000140B293B0
  ~IFile_140B292F0() {} };
struct File_140B292F0 : IFile_140B292F0
{
    void Slot0() override;         // 0x0000000140B293B0
    PathString_140B292F0 tPath;     // 0x008
    void* pUnknown128;              // 0x128
    bool bUnknown130;               // 0x130

    File_140B292F0(const StringView_140B292F0& tView, void* pValue);
};

// 0x0000000140B292F0
File_140B292F0::File_140B292F0(const StringView_140B292F0& tView, void* pValue)
    : tPath(tView), pUnknown128(pValue), bUnknown130(true)
{
}
