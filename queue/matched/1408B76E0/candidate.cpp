struct Progress_1408B7690;
void sub_00000001408B6F60(Progress_1408B7690* pProgress, float fRatio);   // 0x00000001408B6F60

// 0x00000001408B76E0
void sub_00000001408B76E0(void* pThis, void* p2)
{
    sub_00000001408B6F60((Progress_1408B7690*)p2, 1.0f);
}
