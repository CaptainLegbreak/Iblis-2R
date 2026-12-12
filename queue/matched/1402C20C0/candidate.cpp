struct D2UnknownStrc
{
    char unk0x00[0x18];
    void* p18;                              // 0x18
    char unk0x20[0x28 - 0x20];
    void* p28;                              // 0x28
};

D2UnknownStrc* sub_0000000140297B50(void* pContext, void* pArg1, void* pArg2, bool bFlag);   // 0x0000000140297B50

// 0x00000001402C20C0
D2UnknownStrc* sub_00000001402C20C0(void* pContext, bool bFlag, D2UnknownStrc* pUnit)
{
    if (!pUnit)
        return pUnit;
    return sub_0000000140297B50(pContext, pUnit->p18, pUnit->p28, bFlag);
}
