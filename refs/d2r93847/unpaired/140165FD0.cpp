struct D2UnitStrc;

struct sub_0000000140165FD0_Context
{
    void* pVTable;                                   // +0x00
    D2UnitStrc* pUnit;                               // +0x08
    int nSkillId;                                    // +0x10
    unsigned char nDataSet;                          // +0x14
};

int sub_00000001403B5160(unsigned char nDataSet, D2UnitStrc* pUnit, unsigned int nCalc, int nSkillId, int nLevel);   // 0x00000001403B5160

// 0x0000000140165FD0
int sub_0000000140165FD0(sub_0000000140165FD0_Context* pContext, unsigned int* pCalc, int* pLevel)
{
    return sub_00000001403B5160(pContext->nDataSet, pContext->pUnit, *pCalc, pContext->nSkillId, *pLevel);
}
