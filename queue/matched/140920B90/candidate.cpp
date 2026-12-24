struct Handle_14090DBF0;
struct Scene_14090DBF0;
void sub_000000014090DBF0(Handle_14090DBF0* pHandle, Scene_14090DBF0* pScene, bool bVisible);   // 0x000000014090DBF0

// 0x0000000140920B90
void sub_0000000140920B90(char* p1, void* p2)
{
    sub_000000014090DBF0((Handle_14090DBF0*)(*(void**)(p1 + 0x8)), (Scene_14090DBF0*)p2, true);
}
