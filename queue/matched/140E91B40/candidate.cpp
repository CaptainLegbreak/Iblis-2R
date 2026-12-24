// Signed division by a constant: computes the magic multiplier and shift for dividing by d (Hacker's Delight,
// "magic"), or zeroes both when d is 0.
struct SignedMagic_140E91B40
{
    int nMultiplier;                        // 0x00
    int nShift;                             // 0x04

    SignedMagic_140E91B40(int nM, int nS) : nMultiplier(nM), nShift(nS) {}
};

// 0x0000000140E91B40
SignedMagic_140E91B40 sub_0000000140E91B40(int d)
{
    if (d == 0)
        return SignedMagic_140E91B40(0, 0);
    int p;
    unsigned int ad, anc, delta, q1, r1, q2, r2, t;
    const unsigned int two31 = 0x80000000;
    ad = d < 0 ? -d : d;
    t = two31 + ((unsigned int)d >> 31);
    anc = t - 1 - t % ad;
    p = 31;
    q1 = two31 / anc;
    r1 = two31 - q1 * anc;
    q2 = two31 / ad;
    r2 = two31 - q2 * ad;
    do
    {
        p = p + 1;
        q1 = 2 * q1;
        r1 = 2 * r1;
        if (r1 >= anc)
        {
            q1 = q1 + 1;
            r1 = r1 - anc;
        }
        q2 = 2 * q2;
        r2 = 2 * r2;
        if (r2 >= ad)
        {
            q2 = q2 + 1;
            r2 = r2 - ad;
        }
        delta = ad - r2;
    } while (q1 < delta || (q1 == delta && r1 == 0));
    int nMultiplier = q2 + 1;
    if (d < 0)
        nMultiplier = -nMultiplier;
    return SignedMagic_140E91B40(nMultiplier, p - 32);
}
