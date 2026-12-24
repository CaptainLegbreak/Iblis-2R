// Clears the given bits of the 64-bit value pointed to.
// 0x00000001402B8990
void sub_00000001402B8990(unsigned __int64* pValue, unsigned __int64 nMask)
{
    *pValue &= ~nMask;
}
