// Returns 1 for an ASCII letter or digit.
// 0x0000000140971E90
int sub_0000000140971E90(int nChar)
{
    if ((unsigned int)(nChar - '0') < 10 || (unsigned int)(nChar - 'A') < 26 || (unsigned int)(nChar - 'a') < 26)
    {
        return 1;
    }
    return 0;
}
