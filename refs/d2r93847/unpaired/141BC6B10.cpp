unsigned long long sub_0000000141BC69D0(void* pObject);   // 0x0000000141BC69D0

// Bits to bytes, rounded up.
// 0x0000000141BC6B10
unsigned long long sub_0000000141BC6B10(void* pObject)
{
    unsigned long long nBits = sub_0000000141BC69D0(pObject);
    unsigned long long nRemainder = nBits & 7;
    if (nRemainder)
    {
        nBits += 8 - nRemainder;
    }

    return nBits >> 3;
}
