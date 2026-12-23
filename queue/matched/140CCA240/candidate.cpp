struct Arg_140CCA240 { char pad[0x10]; const unsigned char* pBytes; };
struct Owner_140D17990
{
    void ShowRule(unsigned char nIndex);   // 0x0000000140D17990
};

// 0x0000000140CCA240
void sub_0000000140CCA240(void* pThis, const Arg_140CCA240* pArg)
{
    ((Owner_140D17990*)((char*)pThis + 0x168))->ShowRule(*pArg->pBytes);
}
