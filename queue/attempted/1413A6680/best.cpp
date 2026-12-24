// 0x00000001413A6680
unsigned char sub_00000001413A6680(unsigned char nChar)
{
    unsigned int n = nChar; return (n - 'a') <= 25u ? (unsigned char)(n - 0x20) : n;
}
