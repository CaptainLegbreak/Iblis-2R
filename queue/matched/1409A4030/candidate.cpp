struct D2UnknownSourceStrc
{
    char unk0x000[0x288];
    int n288;                               // 0x288
    int n28C;                               // 0x28C
};

struct D2UnknownTargetStrc
{
    char unk0x000[0xA8];
    int nA8;                                // 0xA8
    int nAC;                                // 0xAC
};

// 0x00000001409A4030
void sub_00000001409A4030(D2UnknownSourceStrc* pSource, D2UnknownTargetStrc* pTarget)
{
    pTarget->nA8 = pSource->n288;
    pTarget->nAC = pSource->n28C;
}
