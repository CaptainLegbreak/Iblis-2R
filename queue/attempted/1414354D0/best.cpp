// 0x00000001414354D0
int sub_00000001414354D0(unsigned char nChar)
{
    return (unsigned char)(nChar - 'A') <= 25 ? (unsigned char)(nChar + 0x20) : nChar;
}
