void sub_0000000140ADF190(void* pMember, void* pObject);   // 0x0000000140ADF190
bool sub_0000000140A74100(void* pObject);   // 0x0000000140A74100

// 0x0000000140ADFBE0
bool sub_0000000140ADFBE0(char* pObject)
{
    sub_0000000140ADF190(pObject + 0x88, pObject);
    sub_0000000140A74100(pObject);
    return true;
}
