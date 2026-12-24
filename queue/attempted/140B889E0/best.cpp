bool sub_0000000140B888E0(unsigned short nVersion, unsigned char nMode);   // 0x0000000140B888E0

inline bool AtLeast_140B889E0(unsigned short nLevel, unsigned short nMinimum)
{
    return nLevel >= nMinimum;
}

// Whether a version word reaches the minimum for a tier: tier 0 needs 0x400 (mode 1) or 0x500, tier 1 0x800 or 0xA00,
// any other tier 0xC00 or 0xF00, counting only bits 8 to 12; false when the base check fails.
// 0x0000000140B889E0
bool sub_0000000140B889E0(unsigned short nVersion, int nTier, unsigned char nMode)
{
    if (sub_0000000140B888E0(nVersion, nMode))
    {
        unsigned short nLevel = nVersion & 0x1F00;
        if (nTier == 0)
            return nLevel >= (unsigned short)(nMode == 1 ? 0x400 : 0x500);
        if (nTier == 1)
            return nLevel >= (unsigned short)(nMode == 1 ? 0x800 : 0xA00);
        return nLevel >= (unsigned short)(nMode == 1 ? 0xC00 : 0xF00);
    }
    return false;
}
