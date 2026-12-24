void sub_0000000140B57020(const char* szChannel, int nLevel, const char* szFile, int nLine, const char* szFormat, ...);   // 0x0000000140B57020

struct Instance_14152C930;
Instance_14152C930* sub_00000001407EA880();   // 0x00000001407EA880
void sub_00000001408171C0(Instance_14152C930* pInstance);   // 0x00000001408171C0

enum NVSDK_NGX_Result
{
    NVSDK_NGX_Result_Success = 0x1,
    NVSDK_NGX_Result_Fail = 0xBAD00000,
};
int sub_00000001414AABE0(void* pContext);   // 0x00000001414AABE0
const wchar_t* sub_00000001414A9BC0(NVSDK_NGX_Result InNGXResult);   // 0x00000001414A9BC0

// Whether NGX is initialised, and the DLSS feature handle.
extern bool g_0000000141D5CC68;    // 0x0000000141D5CC68
extern void* g_0000000141D5CC78;   // 0x0000000141D5CC78

// ReleaseDLSSFeatures: waits on the render device, releases the DLSS feature through NGX (logging a failure
// code) and forgets the handle.
// 0x00000001409294E0
void sub_00000001409294E0()
{
    if (!g_0000000141D5CC68)
    {
        sub_0000000140B57020("Render", 4, "<>", 0, "Attempt to ReleaseDLSSFeatures without NGX being initialized.");
        return;
    }
    sub_00000001408171C0(sub_00000001407EA880());
    if (g_0000000141D5CC78)
    {
        int nResult = sub_00000001414AABE0(g_0000000141D5CC78);
        if ((nResult & 0xFFF00000) == NVSDK_NGX_Result_Fail)
            sub_0000000140B57020("Render", 4, "<>", 0, "Failed to NVSDK_NGX_D3D12_ReleaseFeature, code = 0x%08x, info: %ls", nResult, sub_00000001414A9BC0((NVSDK_NGX_Result)nResult));
    }
    g_0000000141D5CC78 = nullptr;
}
