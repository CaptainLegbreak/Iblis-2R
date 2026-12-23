struct Arg_140CCA240 { char pad[0x10]; const unsigned char* pBytes; };
void ShowRule(void* pTarget, unsigned char nValue);   // 0x0000000140D17990

// 0x0000000140CCA240
void sub_0000000140CCA240(void* pThis, const Arg_140CCA240* pArg)
{
    ShowRule((char*)pThis + 0x168, *pArg->pBytes);
}
