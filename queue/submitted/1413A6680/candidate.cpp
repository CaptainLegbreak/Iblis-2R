// 0x00000001413A6680
unsigned char sub_00000001413A6680(unsigned char nChar)
{
    return (unsigned char)(nChar - 'a') <= 25 ? nChar - 0x20 : nChar;
}
