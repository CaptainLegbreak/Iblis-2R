// 0x0000000140A6C3E0
int sub_0000000140A6C3E0(char** ppData)
{
    char* pData = *ppData;
    if (!pData)
    {
        return 0;
    }
    return *(int*)(pData + 8);
}
