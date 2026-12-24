// iblis: eh:sc
struct String_1400357E0;
void sub_000000014005CEA0(String_1400357E0* pString, unsigned long long nLength);   // 0x000000014005CEA0
extern "C" void* __cdecl memcpy(void* pDest, const void* pSrc, unsigned long long nSize);
#pragma intrinsic(memcpy)

struct StringView_140AAF2F0
{
    const char* pText;              // 0x00
    unsigned long long nLength;     // 0x08

    StringView_140AAF2F0(const StringView_140AAF2F0& t) : pText(t.pText), nLength(t.nLength) {}
};

struct String_1400357E0
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10  top bit: pData is the local buffer
    char aBuffer[16];
    String_1400357E0(unsigned long long nLocal) : nSize(0)
    {
        pData = aBuffer;
        pData[0] = 0;
        nCapacity = nLocal;
    }
    ~String_1400357E0();            // 0x000000014005CC00
    void Assign(StringView_140AAF2F0 tV)
    {
        const char* pText = tV.pText;
        unsigned long long nLength = tV.nLength;
        sub_000000014005CEA0(this, nLength);
        if (nLength != 0)
            memcpy(pData, pText, nLength);
        pData[nLength] = 0;
        nSize = nLength;
    }
};
struct PathString_140AAF2F0 : String_1400357E0
{
    char aRest[0x104 - 16];
    PathString_140AAF2F0(StringView_140AAF2F0 tV) : String_1400357E0(0x8000000000000103) { Assign(tV); }
};
struct IFile_140AAF2F0 { virtual void Slot0(); // 0x0000000140AAF3B0
  ~IFile_140AAF2F0() {} };
struct File_140AAF2F0 : IFile_140AAF2F0
{
    void Slot0() override;         // 0x0000000140AAF3B0
    PathString_140AAF2F0 tPath;     // 0x008
    void* pUnknown128;              // 0x128
    bool bUnknown130;               // 0x130

    File_140AAF2F0(const StringView_140AAF2F0& tView, void* pValue);
};

// 0x0000000140AAF2F0
File_140AAF2F0::File_140AAF2F0(const StringView_140AAF2F0& tView, void* pValue)
    : tPath(tView), pUnknown128(pValue), bUnknown130(true)
{
}
