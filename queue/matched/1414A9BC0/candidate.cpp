// NVIDIA NGX SDK's GetNGXResultAsString (nvsdk_ngx_defs.h; DLSS): the name of an NGX result code.
enum NVSDK_NGX_Result
{
    NVSDK_NGX_Result_Success = 0x1,
    NVSDK_NGX_Result_Fail = 0xBAD00000,
    NVSDK_NGX_Result_FAIL_FeatureNotSupported = 0xBAD00001,
    NVSDK_NGX_Result_FAIL_PlatformError = 0xBAD00002,
    NVSDK_NGX_Result_FAIL_FeatureAlreadyExists = 0xBAD00003,
    NVSDK_NGX_Result_FAIL_FeatureNotFound = 0xBAD00004,
    NVSDK_NGX_Result_FAIL_InvalidParameter = 0xBAD00005,
    NVSDK_NGX_Result_FAIL_ScratchBufferTooSmall = 0xBAD00006,
    NVSDK_NGX_Result_FAIL_NotInitialized = 0xBAD00007,
    NVSDK_NGX_Result_FAIL_UnsupportedInputFormat = 0xBAD00008,
    NVSDK_NGX_Result_FAIL_RWFlagMissing = 0xBAD00009,
    NVSDK_NGX_Result_FAIL_MissingInput = 0xBAD0000A,
    NVSDK_NGX_Result_FAIL_UnableToInitializeFeature = 0xBAD0000B,
    NVSDK_NGX_Result_FAIL_OutOfDate = 0xBAD0000C,
    NVSDK_NGX_Result_FAIL_OutOfGPUMemory = 0xBAD0000D,
    NVSDK_NGX_Result_FAIL_UnsupportedFormat = 0xBAD0000E,
    NVSDK_NGX_Result_FAIL_UnableToWriteToAppDataPath = 0xBAD0000F,
    NVSDK_NGX_Result_FAIL_UnsupportedParameter = 0xBAD00010,
};

// 0x00000001414A9BC0
const wchar_t* sub_00000001414A9BC0(NVSDK_NGX_Result InNGXResult)
{
    switch (InNGXResult)
    {
    case NVSDK_NGX_Result_Success: return L"NVSDK_NGX_Result_Success";
    case NVSDK_NGX_Result_Fail: return L"NVSDK_NGX_Result_Fail";
    case NVSDK_NGX_Result_FAIL_FeatureNotSupported: return L"NVSDK_NGX_Result_FAIL_FeatureNotSupported";
    case NVSDK_NGX_Result_FAIL_PlatformError: return L"NVSDK_NGX_Result_FAIL_PlatformError";
    case NVSDK_NGX_Result_FAIL_FeatureAlreadyExists: return L"NVSDK_NGX_Result_FAIL_FeatureAlreadyExists";
    case NVSDK_NGX_Result_FAIL_FeatureNotFound: return L"NVSDK_NGX_Result_FAIL_FeatureNotFound";
    case NVSDK_NGX_Result_FAIL_InvalidParameter: return L"NVSDK_NGX_Result_FAIL_InvalidParameter";
    case NVSDK_NGX_Result_FAIL_ScratchBufferTooSmall: return L"NVSDK_NGX_Result_FAIL_ScratchBufferTooSmall";
    case NVSDK_NGX_Result_FAIL_NotInitialized: return L"NVSDK_NGX_Result_FAIL_NotInitialized";
    case NVSDK_NGX_Result_FAIL_UnsupportedInputFormat: return L"NVSDK_NGX_Result_FAIL_UnsupportedInputFormat";
    case NVSDK_NGX_Result_FAIL_RWFlagMissing: return L"NVSDK_NGX_Result_FAIL_RWFlagMissing";
    case NVSDK_NGX_Result_FAIL_MissingInput: return L"NVSDK_NGX_Result_FAIL_MissingInput";
    case NVSDK_NGX_Result_FAIL_UnableToInitializeFeature: return L"NVSDK_NGX_Result_FAIL_UnableToInitializeFeature";
    case NVSDK_NGX_Result_FAIL_OutOfDate: return L"NVSDK_NGX_Result_FAIL_OutOfDate";
    case NVSDK_NGX_Result_FAIL_OutOfGPUMemory: return L"NVSDK_NGX_Result_FAIL_OutOfGPUMemory";
    case NVSDK_NGX_Result_FAIL_UnsupportedFormat: return L"NVSDK_NGX_Result_FAIL_UnsupportedFormat";
    case NVSDK_NGX_Result_FAIL_UnableToWriteToAppDataPath: return L"NVSDK_NGX_Result_FAIL_UnableToWriteToAppDataPath";
    case NVSDK_NGX_Result_FAIL_UnsupportedParameter: return L"NVSDK_NGX_Result_FAIL_UnsupportedParameter";
    default: return L"unknown NVSDK_NGX_Result value";
    }
}
