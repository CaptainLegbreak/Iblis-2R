// iblis: std:c++17
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
extern "C" long _InterlockedIncrement(long volatile* pAddend);
#pragma intrinsic(_InterlockedExchangeAdd)
#pragma intrinsic(_InterlockedIncrement)

typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

struct Shared_0000000140614050
{
    virtual void Destroy(int nFlags);
    long volatile nRefs;   // 0x08
};

// A counted reference to shared pixel data.
struct SharedRef_0000000140614050
{
    Shared_0000000140614050* pShared;

    SharedRef_0000000140614050(const SharedRef_0000000140614050& tOther) : pShared(tOther.pShared)
    {
        _InterlockedIncrement(&pShared->nRefs);
    }

    SharedRef_0000000140614050& operator=(const SharedRef_0000000140614050& tOther);

    ~SharedRef_0000000140614050()
    {
        Shared_0000000140614050* p = pShared;
        if (p && _InterlockedExchangeAdd(&p->nRefs, -1) == 1)
        {
            p->Destroy(0);
            if (g_0000000141DE7278)
                g_0000000141DE7278(p, 0);
            else
                sub_00000001407E3030(p, 0);
        }
    }
};

void sub_000000014061D0E0(SharedRef_0000000140614050* pRef, Shared_0000000140614050* pShared);   // 0x000000014061D0E0

inline SharedRef_0000000140614050& SharedRef_0000000140614050::operator=(const SharedRef_0000000140614050& tOther)
{
    sub_000000014061D0E0(this, tOther.pShared);
    return *this;
}

// The image dimensions.
struct Size_14104EB40
{
    int aValue[3];
};

// An image: its pixel format, its dimensions and its shared pixel data.
struct Image_14104EB40
{
    int nFormat;                               // 0x00
    Size_14104EB40 tSize;                      // 0x04
    SharedRef_0000000140614050 tData;          // 0x10
};

// Converts pixel data from one format to another; returns empty data when it cannot.
typedef SharedRef_0000000140614050 (*Convert_14104EB40)(const SharedRef_0000000140614050* pData, const Size_14104EB40* pSize, int nFrom, int nTo, void* pContext);

extern const unsigned char g_00000001416D2130[];       // 0x00000001416D2130
extern const Convert_14104EB40 g_00000001416D1EA0[];   // 0x00000001416D1EA0

// The direct converter between two of the 33 pixel formats, or null.
inline Convert_14104EB40 FindConverter_14104EB40(int nFrom, int nTo)
{
    Convert_14104EB40 pfnConvert = nullptr;
    if ((unsigned int)(nFrom - 1) <= 32 && (unsigned int)(nTo - 1) <= 32)
        pfnConvert = g_00000001416D1EA0[g_00000001416D2130[(unsigned int)((nFrom - 1) * 33 + (nTo - 1))]];
    return pfnConvert;
}

// Converts the image to the given pixel format, directly or through format 4; false if no route exists or a step fails.
// 0x000000014104EB40
bool sub_000000014104EB40(Image_14104EB40* pImage, int nFormat, void* pContext)
{
    if (nFormat == pImage->nFormat)
        return true;
    if (!pImage->tData.pShared)
    {
        pImage->nFormat = nFormat;
        return true;
    }
    Convert_14104EB40 pfnConvert = FindConverter_14104EB40(pImage->nFormat, nFormat);
    if (pfnConvert)
    {
        {
            SharedRef_0000000140614050 tResult = pfnConvert(&pImage->tData, &pImage->tSize, pImage->nFormat, nFormat, pContext);
            if (!tResult.pShared)
                return false;
            pImage->tData = tResult;
            pImage->nFormat = nFormat;
        }
        return true;
    }
    if (pImage->nFormat == 4)
        return false;
    bool bToBase = FindConverter_14104EB40(pImage->nFormat, 4) != nullptr;
    bool bFromBase = FindConverter_14104EB40(4, nFormat) != nullptr;
    if (bToBase & bFromBase)
    {
        Image_14104EB40 tTemp = *pImage;
        if (sub_000000014104EB40(&tTemp, 4, nullptr) && sub_000000014104EB40(&tTemp, nFormat, pContext))
        {
            *pImage = tTemp;
            return true;
        }
    }
    return false;
}
