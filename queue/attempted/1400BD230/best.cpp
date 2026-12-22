extern "C" unsigned long long strlen(const char* sz);
struct HINSTANCE__;
extern "C" __declspec(dllimport) HINSTANCE__* __stdcall LoadLibraryA(const char* szName);
typedef long long (__stdcall* FARPROC_1400BD230)();
extern "C" __declspec(dllimport) FARPROC_1400BD230 __stdcall GetProcAddress(HINSTANCE__* hModule, const char* szName);

// 0x14005F220's body, in the unit because link-time code generation knew what it does with its arguments and registers
namespace callee_14005F220 { namespace {
// Finds pNeedle (nNeedleSize bytes) in pText (nTextSize bytes) at or after nStart; returns its offset or -1.
// 0x000000014005F220
__declspec(noinline) unsigned long long sub_000000014005F220(const char* pText, unsigned long long nTextSize, const char* pNeedle, unsigned long long nStart, unsigned long long nNeedleSize)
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
} }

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

struct String_140035890
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[16];                       // 0x18

    String_140035890(const char* szText, unsigned long long nLength) { sub_000000014005CDA0(this, szText, nLength); }
    String_140035890(const char* szText) { sub_000000014005CDA0(this, szText, *szText ? strlen(szText) : 0); }
    ~String_140035890()
    {
        if (!bNotOwned)
            sub_0000000140BB4BD0()->Free(pData);
    }
    unsigned long long Find(const String_140035890& tNeedle) const
    {
        return callee_14005F220::sub_000000014005F220(pData, nSize, tNeedle.pData, 0, tNeedle.nSize);
    }
};

void* sub_00000001407CE520(const char* szName);   // 0x00000001407CE520

struct ProcessorInfo_140B30B90
{
    char unk0x00[0x6B];
    char szBrand[0xC0 - 0x6B];              // 0x6B
};
ProcessorInfo_140B30B90* sub_0000000140BC9820();   // 0x0000000140BC9820

struct Platform_1400BD230
{
    virtual void Slot00(); virtual void Slot01(); virtual void Slot02(); virtual void Slot03();
    virtual void Slot04(); virtual void Slot05(); virtual void Slot06(); virtual void Slot07();
    virtual void Slot08(); virtual void Slot09(); virtual void Slot10(); virtual void Slot11();
    virtual void Slot12(); virtual void Slot13(); virtual void Slot14(); virtual void Slot15();
    virtual void Slot16(); virtual void Slot17(); virtual void Slot18(); virtual void Slot19();
    virtual void Slot20(); virtual void Slot21(); virtual void Slot22(); virtual void Slot23();
    virtual void Slot24(); virtual void Slot25(); virtual void Slot26(); virtual void Slot27();
    virtual void Slot28(); virtual void Slot29(); virtual void Slot30(); virtual void Slot31();
    virtual void Slot32(); virtual void Slot33();
    virtual bool IsHandheld();              // slot 34 (+0x110)
};
struct Services_1400BD230
{
    void* aSlots[16];
    Platform_1400BD230** (*pfnFind)(const void* pKey);   // 0x80
};

extern bool g_0000000141D67E44;   // 0x0000000141D67E44
extern bool g_0000000141D6826E;   // 0x0000000141D6826E
extern int g_00000001419D4E60;   // 0x00000001419D4E60
typedef void (__stdcall* RtlGetDeviceFamilyInfoEnum_1400BD230)(unsigned long long* pUapInfo, unsigned long* pFamily, unsigned long* pForm);
extern RtlGetDeviceFamilyInfoEnum_1400BD230 g_0000000141F684F8;   // 0x0000000141F684F8
extern Services_1400BD230* g_0000000141F40E20;   // 0x0000000141F40E20
extern char g_0000000141D32F60[];   // 0x0000000141D32F60
extern Platform_1400BD230* g_0000000141D32F70;   // 0x0000000141D32F70

// Whether the game runs on a handheld device: the answer is worked out once and kept. Windows saying the device form
// is a handheld, the platform layer saying so, or an AMD Ryzen Z processor makes it one.
// 0x00000001400BD230
bool sub_00000001400BD230(bool bAlways)
{
    if (g_0000000141D67E44)
        return false;
    if (!bAlways && g_0000000141D6826E)
        return false;
    void* pStatus = sub_00000001407CE520("r_device_handheld_status");
    if (g_00000001419D4E60 != -1)
        return g_00000001419D4E60 == 1;

    static HINSTANCE__* s_hNtdll = LoadLibraryA("ntdll.dll");
    unsigned char bResult;
    RtlGetDeviceFamilyInfoEnum_1400BD230 pfnInfo = g_0000000141F684F8;
    unsigned long nForm;
    if (s_hNtdll && !pfnInfo)
        g_0000000141F684F8 = pfnInfo = (RtlGetDeviceFamilyInfoEnum_1400BD230)GetProcAddress(s_hNtdll, "RtlGetDeviceFamilyInfoEnum");
    if (pfnInfo && (pfnInfo(nullptr, nullptr, &nForm), nForm == 0x2E))
    {
        g_00000001419D4E60 = pStatus ? 1 : g_00000001419D4E60;
        bResult = true;
    }
    else
    {
        Platform_1400BD230** ppPlatform;
        if (Services_1400BD230* pServices = g_0000000141F40E20)
        {
            auto pfnFind = pServices->pfnFind;
            ppPlatform = pfnFind(g_0000000141D32F60);
        }
        else
            ppPlatform = &g_0000000141D32F70;
        Platform_1400BD230* pPlatform = *ppPlatform;
        if (!pPlatform)
            g_00000001419D4E60 = 0;
        else
        {
            bResult = pPlatform->IsHandheld();
            g_00000001419D4E60 = bResult ? 1 : 0;
        }
        if (!pPlatform || !bResult)
        {
            struct BrandText { char* pData; unsigned long long nSize; unsigned long long nCapacity; char aBuffer[16]; } tBrand;
            const char* szBrand = sub_0000000140BC9820()->szBrand;
            sub_000000014005CDA0(reinterpret_cast<String_140035890*>(&tBrand), szBrand, *szBrand ? strlen(szBrand) : 0);
            static String_140035890 s_tRyzenZ("AMD Ryzen Z", 11);
            static String_140035890 s_tRyzenAiZ("AMD Ryzen AI Z", 14);
            if (callee_14005F220::sub_000000014005F220(tBrand.pData, tBrand.nSize, s_tRyzenZ.pData, 0, s_tRyzenZ.nSize) != (unsigned long long)-1
                || callee_14005F220::sub_000000014005F220(tBrand.pData, tBrand.nSize, s_tRyzenAiZ.pData, 0, s_tRyzenAiZ.nSize) != (unsigned long long)-1)
                bResult = true;
            else
                bResult = false;
            g_00000001419D4E60 = bResult;
            if (!(tBrand.nCapacity & 0x8000000000000000ull))
            {
                char* pData = tBrand.pData;
                sub_0000000140BB4BD0()->Free(pData);
            }
        }
    }
    return bResult;
}
