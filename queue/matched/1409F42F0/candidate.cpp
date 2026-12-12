// One xorshift32 step.
// 0x00000001409F42F0
unsigned int sub_00000001409F42F0(unsigned int nSeed)
{
    nSeed ^= nSeed << 13;
    nSeed ^= nSeed >> 17;
    nSeed ^= nSeed << 5;
    return nSeed;
}
