struct Twister { unsigned aState[624]; int nIndex; };
void sub_00000001400AE1D0(Twister* t);   // 0x00000001400AE1D0

// 0x00000001400ADDD0
unsigned sub_00000001400ADDD0(Twister* t)
{
    if (t->nIndex == 624)
        sub_00000001400AE1D0(t);
    unsigned y = t->aState[t->nIndex++];
    y ^= y >> 11;
    y ^= (y & 0xFF3A58AD) << 7;
    y ^= (y & 0xFFFFDF8C) << 15;
    return y ^ (y >> 18);
}
