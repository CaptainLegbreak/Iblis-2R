struct Obj_1408C61B0 { void* vtbl; char* pOwner; };
struct Handle_140980790;
struct Scene_140980790;
void sub_0000000140980790(Handle_140980790* pHandle, Scene_140980790* pScene, bool bVisible);   // 0x0000000140980790

// 0x00000001408C61B0
void sub_00000001408C61B0(Obj_1408C61B0* pThis, void* pArg)
{
    sub_0000000140980790((Handle_140980790*)(pThis->pOwner + 0xFE70), (Scene_140980790*)pArg, true);
}
