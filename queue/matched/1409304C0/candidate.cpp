struct Handle_14090DBF0;
struct Scene_14090DBF0;
void sub_000000014090DBF0(Handle_14090DBF0* pHandle, Scene_14090DBF0* pScene, bool bVisible);   // 0x000000014090DBF0

// 0x00000001409304C0
void sub_00000001409304C0(char* pThis, void* p2)
{
    sub_000000014090DBF0((Handle_14090DBF0*)(*(void**)(*(char**)(pThis + 8) + 0x50)), (Scene_14090DBF0*)p2, true);
}
