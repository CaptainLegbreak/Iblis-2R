int* sub_0000000140076480();   // 0x0000000140076480

// 0x0000000140201C50
int sub_0000000140201C50()
{
    int* pValue = sub_0000000140076480();
    if (pValue)
    {
        switch (*pValue)
        {
        case 0:
        case 1:
            return 1;
        }
    }
    return 0;
}
