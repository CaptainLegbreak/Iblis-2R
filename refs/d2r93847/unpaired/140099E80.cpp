// Releases a client unit's light. Body from Iblis-Codex's CUNIT_FreeLight (CUnit.cpp).
struct D2GfxLightStrc;

struct D2UnitStrc
{
    int dwUnitType;                                  // +0x00
    char _unk0x04[0xA4];
    D2GfxLightStrc* pLight;                          // +0xA8
};

void sub_00000001400E33F0(void* pLight);   // 0x00000001400E33F0

// 0x0000000140099E80
void CUNIT_FreeLight(D2UnitStrc* pUnit)
{
    if (pUnit->pLight)
    {
        sub_00000001400E33F0(pUnit->pLight);
        pUnit->pLight = nullptr;
    }
}
