void sub_0000000140D653C0(void* p1, void* p2);   // 0x0000000140D653C0
void sub_0000000140D654E0();   // 0x0000000140D654E0
void* sub_0000000140A69D80();   // 0x0000000140A69D80
void sub_0000000140A6A0B0(void* pRegistry, void* pKey, void* pType);   // 0x0000000140A6A0B0

extern void* g_0000000141DEB860;   // 0x0000000141DEB860
extern void* g_0000000141F64C40;   // 0x0000000141F64C40

// 0x0000000140D65450
void sub_0000000140D65450(void* p1, void* p2)
{
    sub_0000000140D653C0(p1, p2);
    void* pType = g_0000000141DEB860;
    if (!pType)
    {
        sub_0000000140D654E0();
        pType = g_0000000141DEB860;
    }
    void* pKey = g_0000000141F64C40;
    void* pRegistry = sub_0000000140A69D80();
    sub_0000000140A6A0B0(pRegistry, pKey, pType);
}
