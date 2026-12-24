// 0x000000014075D5E0
void* sub_000000014075D5E0(const char* szName);
// 0x000000014075DB60
void sub_000000014075DB60(void* pVar, int nValue);

// 0x00000001418E5E78
extern int g_00000001418E5E78;

// 0x0000000140097550
void sub_0000000140097550(void* pUnused, const int* pValue)
{
    int nValue = *pValue;
    void* pVar = sub_000000014075D5E0("r_frame_limit");
    sub_000000014075DB60(pVar, nValue);
    g_00000001418E5E78 = g_00000001418E5E78 != 0x7FFFFFFF ? nValue : g_00000001418E5E78;
}
