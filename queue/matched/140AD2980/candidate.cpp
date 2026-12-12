// 0x0000000140AD2980
int sub_0000000140AD2980(char* pThis)
{
    char* pObject = *(char**)(pThis + 8);
    if (!pObject)
        return 0;
    return *(int*)(pObject + 0xC0);
}
