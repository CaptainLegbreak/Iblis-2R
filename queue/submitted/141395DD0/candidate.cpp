bool sub_00000001413952D0(void* p);   // 0x00000001413952D0
struct sub_0000000141395DD0_Obj { virtual void A(); virtual void B(); void* pData; };

// 0x0000000141395DD0
void sub_0000000141395DD0(sub_0000000141395DD0_Obj* pThis)
{
    if (!sub_00000001413952D0(pThis->pData))
        pThis->B();
}
