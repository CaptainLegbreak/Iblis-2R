struct Vec4_1404C0E40 { float x, y, z, w; };
struct Owner_1404C0E40 { char pad00[0x70]; void* p70; };
Owner_1404C0E40* sub_000000014066B4D0();   // 0x000000014066B4D0
void* sub_00000001404CDC70(void* p);   // 0x00000001404CDC70
void sub_00000001404C8870(void** pResult, Vec4_1404C0E40* pValue);   // 0x00000001404C8870

// 0x00000001404C0E40
void sub_00000001404C0E40(void* pUnused, float fZ)
{
    Owner_1404C0E40* pOwner = sub_000000014066B4D0();
    void** ppSlot = &pOwner->p70;
    void* pResult = sub_00000001404CDC70(*ppSlot);
    Vec4_1404C0E40 tPos;
    *reinterpret_cast<void**>(&tPos) = ppSlot;
    Vec4_1404C0E40 tValue = { tPos.x, tPos.y, fZ, tPos.w };
    sub_00000001404C8870(&pResult, &tValue);
}
