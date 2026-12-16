void sub_00000001407CEAA0(void* pObject, int nEnabled);   // 0x00000001407CEAA0
void sub_00000001405F15B0(void* pObject);   // 0x00000001405F15B0

extern int g_0000000141E168C4;   // 0x0000000141E168C4
struct GlobalObj
{
    void* p0;
    char a8[8];
};
extern GlobalObj g_0000000141E15E38;   // 0x0000000141E15E38

// 0x00000001400A8200
void sub_00000001400A8200(void* pContext, const int* pValue)
{
    g_0000000141E168C4 = *pValue;
    if (*pValue)
        sub_00000001407CEAA0(g_0000000141E15E38.p0, 1);
    else
        sub_00000001407CEAA0(g_0000000141E15E38.p0, 0);
    sub_00000001405F15B0(g_0000000141E15E38.a8);
}
