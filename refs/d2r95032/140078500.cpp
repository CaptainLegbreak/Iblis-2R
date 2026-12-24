// 0x0000000140078500
// One FNV-1a step: folds a byte into a 64-bit hash.
unsigned long long sub_0000000140078500(unsigned long long nHash, const unsigned char* pByte)
{
    return (nHash ^ *pByte) * 0x100000001B3ull;
}
