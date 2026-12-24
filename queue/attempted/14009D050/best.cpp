struct Twister { unsigned aState[624]; int nIndex; };
void sub_000000014009D450(Twister* t);   // 0x000000014009D450

// 0x000000014009D050
unsigned sub_000000014009D050(Twister* t)
{
    if (t->nIndex == 624)
        sub_000000014009D450(t);
    unsigned y = t->aState[t->nIndex++];
    y ^= y >> 11;
    y ^= (y & 0xFF3A58AD) << 7;
    y ^= (y & 0xFFFFDF8C) << 15;
    return y ^ (y >> 18);
}
