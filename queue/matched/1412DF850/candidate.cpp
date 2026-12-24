// 0x00000001412DF850
int sub_00000001412DF850(char* pThis)
{
    int nOverride = *(int*)(pThis + 0xA0);
    return nOverride ? nOverride : *(int*)(pThis + 8);
}
