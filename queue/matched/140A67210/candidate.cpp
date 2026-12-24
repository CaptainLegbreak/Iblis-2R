struct sub_0000000140A67210_Obj { virtual void Destroy(int nFlags) = 0; };
struct sub_0000000140A67210_Owner { char pad[0x60]; sub_0000000140A67210_Obj* pObj; };

// 0x0000000140A67210
void sub_0000000140A67210(sub_0000000140A67210_Owner* pThis)
{
    if (pThis->pObj)
        pThis->pObj->Destroy(1);
    pThis->pObj = 0;
}
