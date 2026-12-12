// Returns 1 for an ASCII letter or digit.
// 0x00000001409E4AA0
int sub_00000001409E4AA0(int nChar)
{
    if ((unsigned int)(nChar - '0') < 10 || (unsigned int)(nChar - 'A') < 26 || (unsigned int)(nChar - 'a') < 26)
    {
        return 1;
    }
    return 0;
}
