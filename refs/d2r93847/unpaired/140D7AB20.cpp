// 0x0000000140D7AB20
void sub_0000000140D7AB20(int nType, unsigned long long nValue, unsigned long long* pResult)
{
    *pResult = 0;
    switch (nType)
    {
    case 1:
        *pResult = (unsigned char)nValue;
        break;
    case 2:
    case 3:
        *pResult = (unsigned short)nValue;
        break;
    case 4:
    case 5:
    case 7:
        *pResult = (unsigned int)nValue;
        break;
    case 6:
    case 8:
    case 9:
    case 13:
    case 14:
    case 15:
        *pResult = nValue;
        break;
    case 10:
    case 11:
    case 12:
        break;
    }
}
