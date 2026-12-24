struct Obj_140854CB0 { void* vtbl; char* pOwner; };
struct Handle_14090DBF0;
struct Scene_14090DBF0;
void sub_000000014090DBF0(Handle_14090DBF0* pHandle, Scene_14090DBF0* pScene, bool bVisible);   // 0x000000014090DBF0

// 0x0000000140854CB0
void sub_0000000140854CB0(Obj_140854CB0* pThis, void* pArg)
{
    sub_000000014090DBF0((Handle_14090DBF0*)(pThis->pOwner + 0xFE60), (Scene_14090DBF0*)pArg, true);
}
