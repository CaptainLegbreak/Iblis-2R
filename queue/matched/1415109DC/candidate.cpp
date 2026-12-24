// Returns the sign bit of a double, in the position it has in the top 16 bits.
// 0x00000001415109DC
int sub_00000001415109DC(double fValue)
{
    return (int)((*(unsigned long long*)&fValue >> 48) & 0x8000);
}
