void* sub_0000000140F13780(void* pObject);   // 0x0000000140F13780
void sub_0000000140F13630(void* pTarget, void* pValue);   // 0x0000000140F13630
void sub_0000000140F11470(void* pValue);   // 0x0000000140F11470

// 0x0000000140ED7DA0
void sub_0000000140ED7DA0(void* pObject, void* pValue)
{
    void* pTarget = sub_0000000140F13780(pObject);
    sub_0000000140F13630(pTarget, pValue);
    sub_0000000140F11470(pValue);
}
