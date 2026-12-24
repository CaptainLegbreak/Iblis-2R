// 0x00000001414354B0
unsigned char sub_00000001414354B0(unsigned char nChar)
{
     return (nChar - 'a') <= 25u ? (nChar - 0x20) : nChar;
}
