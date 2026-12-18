// Unless the flag at +0x11909 of the block 0x140E21140 returns is set, hands the value pair (a float and an int) to
// the routine D2RLoader redirected to D2RCore (ordinal #118) on the block's member at +0x11760; the first argument is
// not used.

struct sub_00000001407CD8F0_Value
{
    float fValue;                                    // +0x00
    int nValue;                                      // +0x04
};

unsigned char* sub_0000000140E21140();   // 0x0000000140E21140

// D2RLoader redirected this call to D2RCore (0x143E2B136, ordinal #118); the original callee is unknown, so it has
// no marker.
void sub_0000000143E2B136_Unknown(unsigned char* pMember, float fValue, int nValue);

// 0x00000001407CD8F0
void sub_00000001407CD8F0(void* pUnused, const sub_00000001407CD8F0_Value* pValue)
{
    unsigned char* pBlock = sub_0000000140E21140();
    if (!pBlock[0x11909])
    {
        sub_0000000143E2B136_Unknown(pBlock + 0x11760, pValue->fValue, pValue->nValue);
    }
}
