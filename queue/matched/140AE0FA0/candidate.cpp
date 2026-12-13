struct sub_0000000140AE0FA0_Obj { virtual void Destroy(int nFlags) = 0; };
struct sub_0000000140AE0FA0_Owner { char pad[0x60]; sub_0000000140AE0FA0_Obj* pObj; };

// 0x0000000140AE0FA0
void sub_0000000140AE0FA0(sub_0000000140AE0FA0_Owner* pThis)
{
    if (pThis->pObj)
        pThis->pObj->Destroy(1);
    pThis->pObj = 0;
}
