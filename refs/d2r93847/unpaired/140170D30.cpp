// Filters a value: above 6 (except 9) it is kept only while 0x140846210 is set.

bool sub_0000000140846210();   // 0x0000000140846210

// 0x0000000140170D30
int sub_0000000140170D30(int nValue)
{
    if (!sub_0000000140846210() && nValue > 6 && nValue != 9)
    {
        return 0;
    }

    return nValue;
}
