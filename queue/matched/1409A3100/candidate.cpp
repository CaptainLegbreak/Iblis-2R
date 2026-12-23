struct Handle_140980790;
struct Scene_140980790;
void sub_0000000140980790(Handle_140980790* pHandle, Scene_140980790* pScene, bool bVisible);   // 0x0000000140980790

// 0x00000001409A3100
void sub_00000001409A3100(char* pThis, void* p2)
{
    sub_0000000140980790((Handle_140980790*)(*(void**)(*(char**)(pThis + 8) + 0x50)), (Scene_140980790*)p2, true);
}
