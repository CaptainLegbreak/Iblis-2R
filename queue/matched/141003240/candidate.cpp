struct Source_141002F60;
struct Range_141002F60;
void* sub_0000000141003F60(void* p1, Source_141002F60* pSource, void* p3, void* p4, Range_141002F60* pFirst, Range_141002F60* pSecond, int nFlags, void* pDropped, void* pExtra);   // 0x0000000141003F60
// 0x0000000141003240
void* sub_0000000141003240(void* pA, void* pB, void* pC, void* pD, void* pE, void* pF, int nG, void* pI)
{
    return sub_0000000141003F60(pA, (Source_141002F60*)pB, pC, pD, (Range_141002F60*)pE, (Range_141002F60*)pF, nG, false, pI);
}
