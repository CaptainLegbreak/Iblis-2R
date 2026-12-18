// Returns 0x14162E290's value clamped to [0, the maximum at +0x94]. Written from the disassembly.

struct sub_000000014162E1D0_Object
{
    char _unk0x00[0x94];
    float fMaximum;                                  // +0x94
};

float sub_000000014162E290(sub_000000014162E1D0_Object* pObject);   // 0x000000014162E290
// iblis: differs the value comes back in xmm0 and is used here; the verified caller ignored it (void)

// 0x000000014162DCB0
float sub_000000014162DCB0(sub_000000014162E1D0_Object* pObject)
{
    const float fValue = sub_000000014162E290(pObject);
    if (fValue < 0.0f)
    {
        return 0.0f;
    }

    return pObject->fMaximum < fValue ? pObject->fMaximum : fValue;
}
