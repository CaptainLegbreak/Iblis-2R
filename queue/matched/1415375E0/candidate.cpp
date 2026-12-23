struct JsonValue_14136C180;
extern JsonValue_14136C180 g_0000000141EBE588;   // 0x0000000141EBE588
void* sub_00000001415374F0(void* pObject, const char* szKey, void* pArg);   // 0x00000001415374F0
void sub_0000000141536730(void* pResult, void* pValue);   // 0x0000000141536730
// 0x00000001415375E0
void* sub_00000001415375E0(void* pObject, void* pResult, void* pArg, void* pDefault)
{
    void* pValue = sub_00000001415374F0(pObject, "region", pArg);
    if (pValue == &g_0000000141EBE588)
        pValue = pDefault;
    sub_0000000141536730(pResult, pValue);
    return pResult;
}
