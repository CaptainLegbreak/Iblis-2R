bool sub_0000000140D37850(void* pArg, void* pData, void* pArg3, void* pObject);   // 0x0000000140D37850
void sub_0000000140D391F0(char* pObject);   // 0x0000000140D391F0

// 0x0000000140D398E0
void sub_0000000140D398E0(char* pObject, void* pArg, void* pArg3)
{
    if (sub_0000000140D37850(pArg, pObject + 0xA8, pArg3, pObject))
    {
        sub_0000000140D391F0(pObject);
    }
}
