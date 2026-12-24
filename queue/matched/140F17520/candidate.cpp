
// 0x0000000140F17520
int sub_0000000140F17520(char* p)
{
    if (*(int*)(p + 0x17C) == 4 && *(bool*)(p + 0x16C) == 0)
        return 0;
    return 1;
}
