extern "C" void* __cdecl memcpy(void* pDest, const void* pSrc, unsigned long long nSize);
extern "C" unsigned long long __cdecl strlen(const char* pText);
#pragma intrinsic(memcpy, strlen)

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

// The search itself, as it is matched at its own address: that it writes nothing keeps the string in registers over the call.
// 0x000000014005F000
__declspec(noinline) unsigned long long sub_000000014005F000(const char* pText, unsigned long long nTextSize, const char* pNeedle, unsigned long long nStart, unsigned long long nNeedleSize)
{
    if (nStart > nTextSize)
        return (unsigned long long)-1;
    if (nNeedleSize == 0)
        return nStart;
    for (; nStart + nNeedleSize <= nTextSize; ++nStart)
    {
        const char* pCandidate = pText + nStart;
        for (unsigned long long i = 0; ; ++i)
        {
            if (i >= nNeedleSize)
                return nStart;
            if (pCandidate[i] != pNeedle[i])
                break;
        }
    }
    return (unsigned long long)-1;
}

void* sub_0000000140084AD0(void* pThis, const char* szFormat, ...);   // 0x0000000140084AD0
struct Object_14378E3C0_2;
struct Object_14378E3C0_3;
void sub_0000000140B4C850(Object_14378E3C0_2* szOut, unsigned long long nSize, Object_14378E3C0_3* szPath);   // 0x0000000140B4C850
void sub_0000000140B4CC80(char* pDest, unsigned long long nCapacity, const char* pSource, unsigned long long nLimit, const char* szExtension);   // 0x0000000140B4CC80
extern const char g_debug[];   // 0x0000000141568C30

// A string with a 0x9A-character buffer of its own; the capacity's top bit marks that buffer.
struct String_140064800
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aBuffer[0x9B];                     // 0x18

    String_140064800(const char* pText);    // 0x0000000140064800
    String_140064800()
    {
        nSize = 0;
        pData = aBuffer;
        *pData = 0;
        nCapacity = 0x800000000000009Aull;
    }
    ~String_140064800()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            char* p = pData;
            sub_0000000140B3AC60()->Free(p);
        }
    }
    unsigned long long Find(const char* pText, unsigned long long nStart) const
    {
        return sub_000000014005F000(pData, nSize, pText, nStart, *pText ? strlen(pText) : 0);
    }
    void Erase(unsigned long long nStart, unsigned long long nCount)
    {
        if (nCount >= nSize - nStart)
            nCount = nSize - nStart;
        if (nCount)
        {
            const unsigned long long nTail = nSize - nStart - nCount;
            if (nTail)
                memcpy(pData + nStart, pData + nStart + nCount, nTail);
            pData[nStart + nTail] = 0;
            nSize = nStart + nTail;
        } 
    }
};
struct String_1400357E0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
};
// "data/global/tiles/"
extern String_1400357E0 g_0000000141955FF0;   // 0x0000000141955FF0
// "data/hd/env/preset/"
extern String_1400357E0 g_0000000141955D50;   // 0x0000000141955D50

// Where a file name's ending starts, or its end if it has none.
static __forceinline const char* FindExtension(const char* szPath)
{
    const char* pDot = nullptr;
    bool bStart = true;
    for (; *szPath; ++szPath)
    {
        if (*szPath == '/' || *szPath == '\\')
        {
            pDot = nullptr;
            bStart = true;
        }
        else if (*szPath == '.' && !bStart)
            pDot = szPath;
        else
            bStart = false;
    }
    return pDot ? pDot : szPath;
}
// A path of up to 0x9A characters in the form that the file system uses.
struct Path_1404C1F20
{
    union
    {
        char szPath[0x9B];
        void* pNone;   // non-original: any pointer in it gives the path the original's place below the string in the frame
    };

    Path_1404C1F20(const char* szFrom) { sub_0000000140B4C850((Object_14378E3C0_2*)szPath, 0x9B, (Object_14378E3C0_3*)szFrom); }
    void SetExtension(const char* szExtension)
    {
        sub_0000000140B4CC80(szPath, 0x9B, szPath, FindExtension(szPath) - szPath, szExtension);
    }
    void ToLower()
    {
        for (char* p = szPath; *p; ++p)
            *p = *p >= 'A' && *p <= 'Z' ? *p + 0x20 : *p;
    }
};

struct LevelPart_1404C1F20
{
    char szFile[0x3C];
};
struct LevelParts_1404C1F20
{
    char unk0x00[0x40];
    LevelPart_1404C1F20 aParts[1];          // 0x40
};
struct Level_1404C1F20
{
    int n00;                                // 0x00
    int nPart;                              // 0x04
    LevelParts_1404C1F20* pParts;           // 0x08
};

// The name of the translation file that belongs to a level's map file: the same path below another folder, with .json.
// 0x00000001404C1F20
String_140064800 sub_00000001404C1F20(const Level_1404C1F20& tLevel)
{
    Path_1404C1F20 tPath(tLevel.pParts->aParts[tLevel.nPart].szFile);
    tPath.SetExtension(g_debug);
    tPath.ToLower();
    String_140064800 tName(tPath.szPath);
    const unsigned long long nFound = tName.Find(g_0000000141955FF0.pData, 0);
    if (nFound != (unsigned long long)-1)
        tName.Erase(0, nFound + g_0000000141955FF0.nSize);
    String_140064800 tResult;
    sub_0000000140084AD0(&tResult, "%s%s.json", g_0000000141955D50.pData, tName.pData);
    return tResult;
}
