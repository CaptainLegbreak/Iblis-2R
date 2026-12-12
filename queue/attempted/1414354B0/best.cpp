// 0x00000001414354B0
unsigned char sub_00000001414354B0(unsigned char nChar)
{
    unsigned int n = nChar; return (n - 'a') <= 25u ? (unsigned char)(n - 0x20) : n;
}
