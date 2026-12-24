// 0x00000001413AA400
int sub_00000001413AA400(char* pThis)
{
    int* pValue = *(int**)(pThis + 0x10);
    return pValue ? *pValue : 0;
}
