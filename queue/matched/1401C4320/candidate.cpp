int sub_00000001401C39A0(void* p2, int* pOut1, int* pOut2, int nValue, void* p3);   // 0x00000001401C39A0

// 0x00000001401C4320
int sub_00000001401C4320(void* p1, void* p2, void* p3, void* p4, int nValue, int* pOut1, int* pOut2)
{
    *pOut1 = 0;
    *pOut2 = 0;
    return sub_00000001401C39A0(p2, pOut1, pOut2, nValue, p3);
}
