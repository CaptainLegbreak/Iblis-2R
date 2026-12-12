// 0x0000000140256800
void sub_0000000140256800(int nType, unsigned int* pValue)
{
    switch (nType)
    {
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
    case 11:
    case 216:
    case 217:
        *pValue <<= 8;
        break;

    case 57:
    case 58:
        return;
    }
}
