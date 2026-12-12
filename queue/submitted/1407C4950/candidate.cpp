// 0x00000001407C4950
bool sub_00000001407C4950(int c)
{
    if (c == ' ' || (unsigned int)(c - 9) <= 4 || (unsigned int)(c - '0') <= 9)
        return false;
    return true;
}
