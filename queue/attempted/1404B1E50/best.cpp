void* sub_00000001404B1E00(void* pArg1, void* pArg2);   // 0x00000001404B1E00
void* sub_0000000140365260(void* pArg1, void* pArg2, void* (*pfCallback)(void*, void*), void* pArg4, int nArg5);   // 0x0000000140365260

// 0x00000001404B1E50
void* sub_00000001404B1E50(void* pArg1, void* pArg2, void* pArg3)
{
    return sub_0000000140365260(pArg1, pArg2, sub_00000001404B1E00, pArg3, 0);
}
