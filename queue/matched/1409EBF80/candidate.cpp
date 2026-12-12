void sub_00000001409EE600(void* pArg1, void* pArg2, void** ppResult);   // 0x00000001409EE600

// 0x00000001409EBF80
void* sub_00000001409EBF80(void* pArg1, void* pArg2)
{
    void* pResult;
    sub_00000001409EE600(pArg1, pArg2, &pResult);
    return pResult;
}
