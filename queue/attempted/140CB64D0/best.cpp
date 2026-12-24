bool sub_0000000140CB4440(void* pArg, void* pData, void* pArg3, void* pObject);   // 0x0000000140CB4440
void sub_0000000140CB5DE0(char* pObject);   // 0x0000000140CB5DE0

// 0x0000000140CB64D0
void sub_0000000140CB64D0(char* pObject, void* pArg, void* pArg3)
{
    if (sub_0000000140CB4440(pArg, pObject + 0xA8, pArg3, pObject))
    {
        sub_0000000140CB5DE0(pObject);
    }
}
