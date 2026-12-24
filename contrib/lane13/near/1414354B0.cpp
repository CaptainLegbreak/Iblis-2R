// 0x00000001413A6680
unsigned char sub_00000001413A6680(unsigned char nChar)
{
     return (nChar - 'a') <= 25u ? (nChar - 0x20) : nChar;
}
