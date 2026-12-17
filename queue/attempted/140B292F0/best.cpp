inline void* operator new(unsigned long long, void* p) noexcept { return p; }
extern "C" void* __cdecl memcpy(void* pDest, const void* pSrc, unsigned long long nSize);
#pragma intrinsic(memcpy)

struct String_140035890
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10  top bit: pData is the local buffer
    char aBuffer[16];               // 0x18
};

void sub_000000014005CEC0(String_140035890* pString, unsigned long long nLength);   // 0x000000014005CEC0

extern const char g_0000000141776C88[];   // 0x0000000141776C88

struct StringView_140B292F0
{
    const char* pText;              // 0x00
    unsigned long long nLength;     // 0x08
};

// A string with a 260-byte local buffer.
struct PathString_140B292F0
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10  top bit: pData is the local buffer
    char aBuffer[0x104];            // 0x18

    PathString_140B292F0(const StringView_140B292F0& tView)
    {
        const char* pText = tView.pText;
        unsigned long long nLength = tView.nLength;
        nSize = 0;
        pData = aBuffer;
        pData[0] = 0;
        nCapacity = 0x8000000000000103;
        sub_000000014005CEC0((String_140035890*)this, nLength);
        if (nLength != 0)
        {
            memcpy(pData, pText, nLength);
        }
        pData[nLength] = 0;
        nSize = nLength;
    }
};

struct Object_140B292F0
{
    const void* pVtbl;              // 0x000
    PathString_140B292F0 tPath;     // 0x008
    void* pUnknown128;              // 0x128
    bool bUnknown130;               // 0x130

    Object_140B292F0(const StringView_140B292F0& tView, void* pValue)
        : tPath(tView)
    {
        pUnknown128 = pValue;
        bUnknown130 = true;
    }
};

// 0x140B292F0
Object_140B292F0* sub_0000000140B292F0(Object_140B292F0* pThis, const StringView_140B292F0& tView, void* pValue)
{
    pThis->pVtbl = g_0000000141776C88;
    PathString_140B292F0* pPath = &pThis->tPath;
    const char* pText = tView.pText;
    unsigned long long nLength = tView.nLength;
    pPath->nSize = 0;
    pPath->pData = pPath->aBuffer;
    pPath->pData[0] = 0;
    pPath->nCapacity = 0x8000000000000103;
    sub_000000014005CEC0((String_140035890*)pPath, nLength);
    if (nLength != 0)
    {
        memcpy(pPath->pData, pText, nLength);
    }
    pPath->pData[nLength] = 0;
    pPath->nSize = nLength;
    pThis->pUnknown128 = pValue;
    pThis->bUnknown130 = true;
    return pThis;
}
