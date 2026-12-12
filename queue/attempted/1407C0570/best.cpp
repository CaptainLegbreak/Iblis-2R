struct Unk1407C0570Arg
{
    int nValue;                             // 0x00
    bool bFlag;                             // 0x04
};

void sub_00000001407C0430(int nValue, void* pArg2, Unk1407C0570Arg* pArg);   // 0x00000001407C0430

// 0x00000001407C0570
void sub_00000001407C0570(int nValue, void* pArg2)
{
    Unk1407C0570Arg tArg;
    tArg.bFlag = true;
    tArg.nValue = nValue;
    sub_00000001407C0430(nValue, pArg2, &tArg);
}
