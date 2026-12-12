// Scrambles the 32-bit value in place: add 0x828B2D7, then xor 0x4B71378.

// 0x0000000140259580
void sub_0000000140259580(unsigned int* pnValue)
{
    *pnValue = (*pnValue + 0x828B2D7) ^ 0x4B71378;
}
