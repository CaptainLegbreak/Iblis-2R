void sub_0000000140BD1C10(const char* szChannel, int nLevel, const char* szFile, int nLine, const char* szFormat, ...);   // 0x0000000140BD1C10

struct Instance_1415BB0D0;
Instance_1415BB0D0* sub_000000014085BA30();   // 0x000000014085BA30
void sub_0000000140888560(Instance_1415BB0D0* pInstance);   // 0x0000000140888560

enum NVSDK_NGX_Result
{
    NVSDK_NGX_Result_Success = 0x1,
    NVSDK_NGX_Result_Fail = 0xBAD00000,
};
int sub_0000000141539220(void* pContext);   // 0x0000000141539220
const wchar_t* sub_0000000141538200(NVSDK_NGX_Result InNGXResult);   // 0x0000000141538200

// Whether NGX is initialised, and the DLSS feature handle.
extern bool g_0000000141E4BF18;    // 0x0000000141E4BF18
extern void* g_0000000141E4BF28;   // 0x0000000141E4BF28

// ReleaseDLSSFeatures: waits on the render device, releases the DLSS feature through NGX (logging a failure
// code) and forgets the handle.
// 0x000000014099C120
void sub_000000014099C120()
{
    if (!g_0000000141E4BF18)
    {
        sub_0000000140BD1C10("Render", 4, "<>", 0, "Attempt to ReleaseDLSSFeatures without NGX being initialized.");
        return;
    }
    sub_0000000140888560(sub_000000014085BA30());
    if (g_0000000141E4BF28)
    {
        int nResult = sub_0000000141539220(g_0000000141E4BF28);
        if ((nResult & 0xFFF00000) == NVSDK_NGX_Result_Fail)
            sub_0000000140BD1C10("Render", 4, "<>", 0, "Failed to NVSDK_NGX_D3D12_ReleaseFeature, code = 0x%08x, info: %ls", nResult, sub_0000000141538200((NVSDK_NGX_Result)nResult));
    }
    g_0000000141E4BF28 = nullptr;
}
