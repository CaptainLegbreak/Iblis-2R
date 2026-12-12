// Reads an int and stores it into two fields of the object sub_000000014085BA30 returns for the first argument.
char* sub_000000014085BA30(void* pContext);   // 0x000000014085BA30
// iblis: differs the other declaration takes no parameters; this call passes its arguments in registers

// 0x00000001400A7E80
void sub_00000001400A7E80(void* pContext, const int* pValue)
{
    int nValue = *pValue;
    char* pObject = sub_000000014085BA30(pContext);
    *(int*)(pObject + 0x66a4) = nValue;
    *(int*)(pObject + 0x14d14) = nValue;
}
