void sub_000000014075DB60(void* pObject, int nEnabled);   // 0x000000014075DB60
void sub_00000001405827B0(void* pObject);   // 0x00000001405827B0

extern int g_0000000141D27644;   // 0x0000000141D27644
struct GlobalObj
{
    void* p0;
    char a8[8];
};
extern GlobalObj g_0000000141D26BB8;   // 0x0000000141D26BB8

// 0x0000000140097670
void sub_0000000140097670(void* pContext, const int* pValue)
{
    g_0000000141D27644 = *pValue;
    if (*pValue)
        sub_000000014075DB60(g_0000000141D26BB8.p0, 1);
    else
        sub_000000014075DB60(g_0000000141D26BB8.p0, 0);
    sub_00000001405827B0(g_0000000141D26BB8.a8);
}
