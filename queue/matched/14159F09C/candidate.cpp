// Returns the sign bit of a double, in the position it has in the top 16 bits.
// 0x000000014159F09C
int sub_000000014159F09C(double fValue)
{
    return (int)((*(unsigned long long*)&fValue >> 48) & 0x8000);
}
