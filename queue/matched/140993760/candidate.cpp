struct Handle_140980790;
struct Scene_140980790;
void sub_0000000140980790(Handle_140980790* pHandle, Scene_140980790* pScene, bool bVisible);   // 0x0000000140980790

// 0x0000000140993760
void sub_0000000140993760(char* p1, void* p2)
{
    sub_0000000140980790((Handle_140980790*)(*(void**)(p1 + 0x8)), (Scene_140980790*)p2, true);
}
