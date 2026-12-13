struct Vec4_14052F6E0 { float x, y, z, w; };
struct Owner_14052F6E0 { char pad00[0x70]; void* p70; };
Owner_14052F6E0* sub_00000001406DB100();   // 0x00000001406DB100
void* sub_000000014053C510(void* p);   // 0x000000014053C510
void sub_0000000140537110(void** pResult, Vec4_14052F6E0* pValue);   // 0x0000000140537110

// 0x000000014052F6E0
void sub_000000014052F6E0(void* pUnused, float fZ)
{
    Owner_14052F6E0* pOwner = sub_00000001406DB100();
    void** ppSlot = &pOwner->p70;
    void* pResult = sub_000000014053C510(*ppSlot);
    Vec4_14052F6E0 tPos;
    *reinterpret_cast<void**>(&tPos) = ppSlot;
    Vec4_14052F6E0 tValue = { tPos.x, tPos.y, fZ, tPos.w };
    sub_0000000140537110(&pResult, &tValue);
}
