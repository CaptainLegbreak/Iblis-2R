// NVIDIA NGX SDK: initialises NGX through the newer entry point when the runtime offers it, passing the caller's
// feature info with an internal block attached; the older entry point is used otherwise, and refuses feature info
// that lists search paths (it cannot take them).
enum NVSDK_NGX_Result_1414AAAC0
{
    NVSDK_NGX_Result_Success_1414AAAC0 = 0x1,
    NVSDK_NGX_Result_FAIL_OutOfDate_1414AAAC0 = 0xBAD0000C,
};

struct NVSDK_NGX_PathListInfo_1414AAAC0
{
    const wchar_t* const* Path;             // 0x00
    unsigned int Length;                    // 0x08
};

struct NVSDK_NGX_FeatureCommonInfo_Internal_1414AAAC0
{
    unsigned char nVersion;                 // 0x00
    unsigned char nFlags;                   // 0x01
};

struct NVSDK_NGX_LoggingInfo_1414AAAC0
{
    void* LoggingCallback;                  // 0x00
    int MinimumLoggingLevel;                // 0x08
    bool DisableOtherLoggingSinks;          // 0x0C
};

struct NVSDK_NGX_FeatureCommonInfo_1414AAAC0
{
    NVSDK_NGX_PathListInfo_1414AAAC0 PathListInfo;                  // 0x00
    NVSDK_NGX_FeatureCommonInfo_Internal_1414AAAC0* InternalData;   // 0x10
    NVSDK_NGX_LoggingInfo_1414AAAC0 LoggingInfo;                    // 0x18
};

typedef NVSDK_NGX_Result_1414AAAC0 (*InitExt_1414AAAC0)(unsigned long long InApplicationId, const wchar_t* InApplicationDataPath,
    void* InDevice, int InSDKVersion, const NVSDK_NGX_FeatureCommonInfo_1414AAAC0* InFeatureInfo);
typedef NVSDK_NGX_Result_1414AAAC0 (*Init_1414AAAC0)(unsigned long long InApplicationId, const wchar_t* InApplicationDataPath,
    void* InDevice, int InSDKVersion);
extern InitExt_1414AAAC0 g_0000000141C4B858;   // 0x0000000141C4B858
extern Init_1414AAAC0 g_0000000141C4B850;      // 0x0000000141C4B850

typedef void (*GuardCheck_000000014154F220)(void* pTarget);
extern GuardCheck_000000014154F220 g_000000014154F220;   // 0x000000014154F220

NVSDK_NGX_Result_1414AAAC0 sub_00000001414AA370(const wchar_t* InApplicationDataPath, void* InDevice, const NVSDK_NGX_FeatureCommonInfo_1414AAAC0* InFeatureInfo, int InSDKVersion);   // 0x00000001414AA370

// 0x00000001414AAAC0
NVSDK_NGX_Result_1414AAAC0 sub_00000001414AAAC0(unsigned long long InApplicationId, const wchar_t* InApplicationDataPath,
    void* InDevice, const NVSDK_NGX_FeatureCommonInfo_1414AAAC0* InFeatureInfo, int InSDKVersion)
{
    NVSDK_NGX_Result_1414AAAC0 eResult = sub_00000001414AA370(InApplicationDataPath, InDevice, InFeatureInfo, InSDKVersion);
    if (eResult != NVSDK_NGX_Result_Success_1414AAAC0)
        return eResult;
    InitExt_1414AAAC0 pfnInitExt = g_0000000141C4B858;
    if (pfnInitExt)
    {
        NVSDK_NGX_FeatureCommonInfo_Internal_1414AAAC0 tInternal;
        tInternal.nVersion = 0;
        tInternal.nFlags = 0;
        NVSDK_NGX_FeatureCommonInfo_1414AAAC0 tInfo;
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
        g_000000014154F220((void*)pfnInitExt);
        return pfnInitExt(InApplicationId, InApplicationDataPath, InDevice, InSDKVersion, &tInfo);
    }
    if (InFeatureInfo && InFeatureInfo->PathListInfo.Path && InFeatureInfo->PathListInfo.Length > 0)
        return NVSDK_NGX_Result_FAIL_OutOfDate_1414AAAC0;
    Init_1414AAAC0 pfnInit = g_0000000141C4B850;
    g_000000014154F220((void*)pfnInit);
    return pfnInit(InApplicationId, InApplicationDataPath, InDevice, InSDKVersion);
}
