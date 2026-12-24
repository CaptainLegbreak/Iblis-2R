// 0x0000000140753D80
bool sub_0000000140753D80(int c)
{
    if (c == ' ' || (unsigned int)(c - 9) <= 4 || (unsigned int)(c - '0') <= 9)
        return false;
    return true;
}
