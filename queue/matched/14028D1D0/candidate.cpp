void* sub_0000000140246CA0(unsigned char nFlag, void* pFirst, void* pSecond, int nThird, int nFourth);   // 0x0000000140246CA0
struct sub_000000014028D1D0_Object { char pad[0x18]; void* pFirst; char pad2[0x28]; int nThird; int nFourth; };

// 0x000000014028D1D0
void* sub_000000014028D1D0(sub_000000014028D1D0_Object* pObject, bool bFlag, void* pSecond)
{
    return sub_0000000140246CA0(bFlag, pObject->pFirst, pSecond, pObject->nThird, pObject->nFourth);
}
