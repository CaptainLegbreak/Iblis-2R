extern const unsigned int g_0000000141590210[];   // 0x0000000141590210

struct OpInfo_000000014158F990
{
    unsigned int n00;
    unsigned int n04;
    unsigned int n08;
    unsigned int nOperands;        // 0x0C
};
extern const OpInfo_000000014158F990 g_000000014158F990[];   // 0x000000014158F990

static __forceinline OpInfo_000000014158F990 GetInfo(unsigned char nKind) { return g_000000014158F990[nKind]; }
// Returns the operands of a node kind in reverse order when the kind is flagged for it (copied into pReversed),
// or pOperands unchanged.
// 0x00000001409C3C10
const float* sub_00000001409C3C10(unsigned char nKind, const float* pOperands, float* pReversed)
{
    const float* const pResult = pOperands;
    if (nKind < 0x88 && (g_0000000141590210[nKind] & 0x100))
    {
        unsigned int i = GetInfo(nKind).nOperands, j = 0;
        while (i)
            pReversed[j++] = pOperands[--i];
        return pReversed;
    }
    return pResult;
}
