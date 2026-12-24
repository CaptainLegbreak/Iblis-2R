struct D2Record140BC1890Strc
{
    unsigned char pad0x00[0x8];         // 0x00
    __int64 nField;                     // 0x08
};

// Updates a member of its record argument (+=) from argument 3.
// 0x0000000140B47550
void sub_0000000140B47550(D2Record140BC1890Strc* pRecord, void* pUnused1, __int64 nValue)
{
    pRecord->nField += nValue;
}
