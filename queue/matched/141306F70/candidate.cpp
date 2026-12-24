bool sub_0000000141306470(void* p);   // 0x0000000141306470
struct sub_0000000141306F70_Obj { virtual void A(); virtual void B(); void* pData; };

// 0x0000000141306F70
void sub_0000000141306F70(sub_0000000141306F70_Obj* pThis)
{
    if (!sub_0000000141306470(pThis->pData))
        pThis->B();
}
