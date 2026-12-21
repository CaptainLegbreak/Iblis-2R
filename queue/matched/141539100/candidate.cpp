// NVIDIA NGX SDK: initialises NGX through the newer entry point when the runtime offers it, passing the caller's
// feature info with an internal block attached; the older entry point is used otherwise, and refuses feature info
// that lists search paths (it cannot take them).
enum NVSDK_NGX_Result_141539100
{
    NVSDK_NGX_Result_Success_141539100 = 0x1,
    NVSDK_NGX_Result_FAIL_OutOfDate_141539100 = 0xBAD0000C,
};

struct NVSDK_NGX_PathListInfo_141539100
{
    const wchar_t* const* Path;             // 0x00
    unsigned int Length;                    // 0x08
};

struct NVSDK_NGX_FeatureCommonInfo_Internal_141539100
{
    unsigned char nVersion;                 // 0x00
    unsigned char nFlags;                   // 0x01
};

struct NVSDK_NGX_LoggingInfo_141539100
{
    void* LoggingCallback;                  // 0x00
    int MinimumLoggingLevel;                // 0x08
    bool DisableOtherLoggingSinks;          // 0x0C
};

struct NVSDK_NGX_FeatureCommonInfo_141539100
{
    NVSDK_NGX_PathListInfo_141539100 PathListInfo;                  // 0x00
    NVSDK_NGX_FeatureCommonInfo_Internal_141539100* InternalData;   // 0x10
    NVSDK_NGX_LoggingInfo_141539100 LoggingInfo;                    // 0x18
};

typedef NVSDK_NGX_Result_141539100 (*InitExt_141539100)(unsigned long long InApplicationId, const wchar_t* InApplicationDataPath,
    void* InDevice, int InSDKVersion, const NVSDK_NGX_FeatureCommonInfo_141539100* InFeatureInfo);
typedef NVSDK_NGX_Result_141539100 (*Init_141539100)(unsigned long long InApplicationId, const wchar_t* InApplicationDataPath,
    void* InDevice, int InSDKVersion);
extern InitExt_141539100 g_0000000141D3AA58;   // 0x0000000141D3AA58
extern Init_141539100 g_0000000141D3AA50;      // 0x0000000141D3AA50

typedef void (*GuardCheck_00000001415DD258)(void* pTarget);
extern GuardCheck_00000001415DD258 g_00000001415DD258;   // 0x00000001415DD258

NVSDK_NGX_Result_141539100 sub_00000001415389B0(const wchar_t* InApplicationDataPath, void* InDevice, const NVSDK_NGX_FeatureCommonInfo_141539100* InFeatureInfo, int InSDKVersion);   // 0x00000001415389B0

// 0x0000000141539100
NVSDK_NGX_Result_141539100 sub_0000000141539100(unsigned long long InApplicationId, const wchar_t* InApplicationDataPath,
    void* InDevice, const NVSDK_NGX_FeatureCommonInfo_141539100* InFeatureInfo, int InSDKVersion)
{
    NVSDK_NGX_Result_141539100 eResult = sub_00000001415389B0(InApplicationDataPath, InDevice, InFeatureInfo, InSDKVersion);
    if (eResult != NVSDK_NGX_Result_Success_141539100)
        return eResult;
    InitExt_141539100 pfnInitExt = g_0000000141D3AA58;
    if (pfnInitExt)
    {
        NVSDK_NGX_FeatureCommonInfo_Internal_141539100 tInternal;
        tInternal.nVersion = 0;
        tInternal.nFlags = 0;
        NVSDK_NGX_FeatureCommonInfo_141539100 tInfo;
        if (InFeatureInfo)
            tInfo = *InFeatureInfo;
        else
        {
            tInfo.PathListInfo.Path = nullptr;
            tInfo.PathListInfo.Length = 0;
            tInfo.LoggingInfo.DisableOtherLoggingSinks = false;
            tInfo.LoggingInfo.LoggingCallback = nullptr;
            tInfo.LoggingInfo.MinimumLoggingLevel = 0;
        }
        tInfo.InternalData = &tInternal;
        g_00000001415DD258((void*)pfnInitExt);
        return pfnInitExt(InApplicationId, InApplicationDataPath, InDevice, InSDKVersion, &tInfo);
    }
    if (InFeatureInfo && InFeatureInfo->PathListInfo.Path && InFeatureInfo->PathListInfo.Length > 0)
        return NVSDK_NGX_Result_FAIL_OutOfDate_141539100;
    Init_141539100 pfnInit = g_0000000141D3AA50;
    g_00000001415DD258((void*)pfnInit);
    return pfnInit(InApplicationId, InApplicationDataPath, InDevice, InSDKVersion);
}
