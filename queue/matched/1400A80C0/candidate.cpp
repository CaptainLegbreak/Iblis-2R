// 0x00000001407CE520
void* sub_00000001407CE520(const char* szName);
// 0x00000001407CEAA0
void sub_00000001407CEAA0(void* pVar, int nValue);

// 0x00000001419D4E5C
extern int g_00000001419D4E5C;

// 0x00000001400A80C0
void sub_00000001400A80C0(void* pUnused, const int* pValue)
{
    int nValue = *pValue;
    void* pVar = sub_00000001407CE520("r_frame_limit");
    sub_00000001407CEAA0(pVar, nValue);
    g_00000001419D4E5C = g_00000001419D4E5C != 0x7FFFFFFF ? nValue : g_00000001419D4E5C;
}
