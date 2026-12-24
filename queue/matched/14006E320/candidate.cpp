struct Settings_077F30
{
    char pad0[0x18];
    float f18;
};

extern Settings_077F30* g_0000000141D22448;   // 0x0000000141D22448
bool sub_00000001400B3BD0();   // 0x00000001400B3BD0
void sub_00000001402255F0(void* pThis, bool bFlag, float fValue);   // 0x00000001402255F0

// 0x000000014006E320
void sub_000000014006E320(void* pThis)
{
    float fValue = g_0000000141D22448->f18;
    bool bFlag = sub_00000001400B3BD0();
    sub_00000001402255F0(pThis, bFlag, fValue);
}
