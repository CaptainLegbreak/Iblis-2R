// 0x00000001414E3934
void sub_00000001414E3934(char** ppBase, char* pInfo, int nValue)
{
    *(int*)(*ppBase + *(int*)(pInfo + 0x1C)) = nValue;
}
