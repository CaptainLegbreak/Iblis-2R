struct JsonValue_1412DD920;
extern JsonValue_1412DD920 g_0000000141DCF2B0;   // 0x0000000141DCF2B0
void* sub_00000001414A8EB0(void* pObject, const char* szKey, void* pArg);   // 0x00000001414A8EB0
void sub_00000001414A80F0(void* pResult, void* pValue);   // 0x00000001414A80F0
// 0x00000001414A8FA0
void* sub_00000001414A8FA0(void* pObject, void* pResult, void* pArg, void* pDefault)
{
    void* pValue = sub_00000001414A8EB0(pObject, "region", pArg);
    if (pValue == &g_0000000141DCF2B0)
        pValue = pDefault;
    sub_00000001414A80F0(pResult, pValue);
    return pResult;
}
