struct Arg_140C4F350 { char pad[0x10]; const unsigned char* pBytes; };
struct Owner_140C94F50
{
    void ShowRule(unsigned char nIndex);   // 0x0000000140C94F50
};

// 0x0000000140C4F350
void sub_0000000140C4F350(void* pThis, const Arg_140C4F350* pArg)
{
    ((Owner_140C94F50*)((char*)pThis + 0x168))->ShowRule(*pArg->pBytes);
}
