
// 0x0000000140F9B870
int sub_0000000140F9B870(char* p)
{
    if (*(int*)(p + 0x168) == 4 && *(bool*)(p + 0x16C) == 0)
        return 0;
    return 1;
}
