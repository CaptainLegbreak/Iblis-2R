// MonsterMode.cpp: runs 0x140447B80 in mode 1 with a parameter record holding the unit and the argument.

struct D2GameStrc;
struct D2UnitStrc;

struct sub_0000000140446E80_Params
{
    void* pUnknown;                                  // +0x00
    D2UnitStrc* pUnit;                               // +0x08
    void* pArg;                                      // +0x10
    void* pUnknown0x18;                              // +0x18
    void* pUnknown0x20;                              // +0x20

    sub_0000000140446E80_Params() {}
};

void* sub_0000000140447B80(D2GameStrc* pGame, D2UnitStrc* pUnit, int nMode, sub_0000000140446E80_Params* pParams);   // 0x0000000140447B80

// 0x0000000140446E80
void* sub_0000000140446E80(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pArg)
{
    sub_0000000140446E80_Params tParams;
    tParams.pUnit = pUnit;
    tParams.pArg = pArg;
    return sub_0000000140447B80(pGame, pUnit, 1, &tParams);
}
