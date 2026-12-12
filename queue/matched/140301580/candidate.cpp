// Clears the given bits of the 64-bit value pointed to.
// 0x0000000140301580
void sub_0000000140301580(unsigned __int64* pValue, unsigned __int64 nMask)
{
    *pValue &= ~nMask;
}
