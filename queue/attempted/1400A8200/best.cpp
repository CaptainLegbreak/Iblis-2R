void sub_00000001407CEAA0(void* pObject, bool bEnabled);   // 0x00000001407CEAA0
void sub_00000001405F15B0(void* pObject);   // 0x00000001405F15B0

extern int g_0000000141E168C4;   // 0x0000000141E168C4
extern void* g_0000000141E15E38;   // 0x0000000141E15E38
extern char g_0000000141E15E40[];   // 0x0000000141E15E40

// 0x00000001400A8200
void sub_00000001400A8200(void* pContext, const int* pValue)
{
    int nValue = *pValue;
    g_0000000141E168C4 = nValue;
    if (nValue)
    {
        sub_00000001407CEAA0(g_0000000141E15E38, true);
    }
    else
    {
        sub_00000001407CEAA0(g_0000000141E15E38, false);
    }
    sub_00000001405F15B0(g_0000000141E15E40);
}
