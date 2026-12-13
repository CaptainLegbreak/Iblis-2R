// Maps an item group to its display category.
// 0x0000000140B31BB0
unsigned char sub_0000000140B31BB0(unsigned int nGroup)
{
    switch (nGroup)
    {
    case 0:
        return 0;
    case 2:
        return 6;
    case 3:
        return 7;
    case 4:
    case 10:
        return 3;
    case 5:
        return 5;
    case 7:
        return 10;
    case 9:
        return 11;
    case 12:
        return 9;
    case 13:
        return 15;
    case 15:
        return 2;
    case 21:
        return 12;
    case 11:
        return 16;
    case 23:
        return 18;
    default:
        return 1;
    }
}
