void sub_0000000140758010(void* p1, void* p2);   // 0x0000000140758010
void sub_0000000140758130();   // 0x0000000140758130
void* sub_0000000140A69D80();   // 0x0000000140A69D80
struct Owned_140718EE0;
void* sub_0000000140A6A0B0(void* pManager, void* pKey, Owned_140718EE0* pValue);   // 0x0000000140A6A0B0
extern void* g_0000000141DDCEB0;   // 0x0000000141DDCEB0
extern void* g_0000000141EF8608;   // 0x0000000141EF8608

// 0x00000001407580A0
void sub_00000001407580A0(void* p1, void* p2)
{
    sub_0000000140758010(p1, p2);
    void* pValue = g_0000000141DDCEB0;
    if (!pValue)
    {
        sub_0000000140758130();
        pValue = g_0000000141DDCEB0;
    }
    void* pKey = g_0000000141EF8608;
    void* pManager = sub_0000000140A69D80();
    sub_0000000140A6A0B0(pManager, pKey, (Owned_140718EE0*)pValue);
}
