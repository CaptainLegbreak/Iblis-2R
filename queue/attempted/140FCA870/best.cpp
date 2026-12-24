// iblis: std:c++17
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
extern "C" long _InterlockedIncrement(long volatile* pAddend);
#pragma intrinsic(_InterlockedExchangeAdd)
#pragma intrinsic(_InterlockedIncrement)

typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

struct Shared_00000001405A5060
{
    virtual void Destroy(int nFlags);
    long volatile nRefs;   // 0x08
};

// A counted reference to shared pixel data.
struct SharedRef_00000001405A5060
{
    Shared_00000001405A5060* pShared;

    SharedRef_00000001405A5060(const SharedRef_00000001405A5060& tOther) : pShared(tOther.pShared)
    {
        _InterlockedIncrement(&pShared->nRefs);
    }

    SharedRef_00000001405A5060& operator=(const SharedRef_00000001405A5060& tOther);

    ~SharedRef_00000001405A5060()
    {
        Shared_00000001405A5060* p = pShared;
        if (p && _InterlockedExchangeAdd(&p->nRefs, -1) == 1)
        {
            p->Destroy(0);
            if (g_0000000141CF8068)
                g_0000000141CF8068(p, 0);
            else
                sub_0000000140771F10(p, 0);
        }
    }
};

void sub_00000001405AD780(SharedRef_00000001405A5060* pRef, Shared_00000001405A5060* pShared);   // 0x00000001405AD780

inline SharedRef_00000001405A5060& SharedRef_00000001405A5060::operator=(const SharedRef_00000001405A5060& tOther)
{
    sub_00000001405AD780(this, tOther.pShared);
    return *this;
}

// The image dimensions.
struct Size_140FCA870
{
    int aValue[3];
};

// An image: its pixel format, its dimensions and its shared pixel data.
struct Image_140FCA870
{
    int nFormat;                               // 0x00
    Size_140FCA870 tSize;                      // 0x04
    SharedRef_00000001405A5060 tData;          // 0x10
};

// Converts pixel data from one format to another; returns empty data when it cannot.
typedef SharedRef_00000001405A5060 (*Convert_140FCA870)(const SharedRef_00000001405A5060* pData, const Size_140FCA870* pSize, int nFrom, int nTo, void* pContext);

extern const unsigned char g_00000001415E9F50[];       // 0x00000001415E9F50
extern const Convert_140FCA870 g_00000001415EA3D0[];   // 0x00000001415EA3D0

// The direct converter between two of the 33 pixel formats, or null.
inline Convert_140FCA870 FindConverter_140FCA870(int nFrom, int nTo)
{
    Convert_140FCA870 pfnConvert = nullptr;
    if ((unsigned int)(nFrom - 1) <= 32 && (unsigned int)(nTo - 1) <= 32)
        pfnConvert = g_00000001415EA3D0[g_00000001415E9F50[(unsigned int)((nFrom - 1) * 33 + (nTo - 1))]];
    return pfnConvert;
}

// Converts the image to the given pixel format, directly or through format 4; false if no route exists or a step fails.
// 0x0000000140FCA870
bool sub_0000000140FCA870(Image_140FCA870* pImage, int nFormat, void* pContext)
{
    if (nFormat == pImage->nFormat)
        return true;
    if (!pImage->tData.pShared)
    {
        pImage->nFormat = nFormat;
        return true;
    }
    Convert_140FCA870 pfnConvert = FindConverter_140FCA870(pImage->nFormat, nFormat);
    if (pfnConvert)
    {
        {
            SharedRef_00000001405A5060 tResult = pfnConvert(&pImage->tData, &pImage->tSize, pImage->nFormat, nFormat, pContext);
            if (!tResult.pShared)
                return false;
            pImage->tData = tResult;
            pImage->nFormat = nFormat;
        }
        return true;
    }
    if (pImage->nFormat == 4)
        return false;
    bool bToBase = FindConverter_140FCA870(pImage->nFormat, 4) != nullptr;
    bool bFromBase = FindConverter_140FCA870(4, nFormat) != nullptr;
    if (bToBase & bFromBase)
    {
        Image_140FCA870 tTemp = *pImage;
        if (sub_0000000140FCA870(&tTemp, 4, nullptr) && sub_0000000140FCA870(&tTemp, nFormat, pContext))
        {
            *pImage = tTemp;
            return true;
        }
    }
    return false;
}
