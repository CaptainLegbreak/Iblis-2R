char* sub_00000001400D96A0(void* pArg1, void* pArg2, void* pArg3);   // 0x00000001400D96A0
void* sub_00000001401A0210(char* pRecord, void* pValue);   // 0x00000001401A0210

// 0x000000014019DAA0
void* sub_000000014019DAA0(void* pArg1, void* pValue)
{
    return sub_00000001401A0210(sub_00000001400D96A0(pArg1, nullptr, nullptr) + 0x32, pValue);
}
