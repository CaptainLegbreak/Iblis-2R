struct Desc_14061F330 { void* a; void* b; void* c; };
struct Obj_14061F330 { void* p0; Desc_14061F330 tDesc; };
void sub_0000000140616680(Desc_14061F330* pDesc); // 0x0000000140616680

// 0x000000014061F330
void sub_000000014061F330(Obj_14061F330* pObj)
{
    Desc_14061F330 tDesc = pObj->tDesc;
    sub_0000000140616680(&tDesc);
}
