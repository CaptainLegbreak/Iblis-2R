// 0x00000001409F26D0
int sub_00000001409F26D0(char** ppData)
{
    char* pData = *ppData;
    if (!pData)
    {
        return 0;
    }
    return *(int*)(pData + 8);
}
