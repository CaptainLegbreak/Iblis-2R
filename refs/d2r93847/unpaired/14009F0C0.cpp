// Client unit free. Shape from Iblis-Codex's CUNIT_FreeUnit (CUnit.cpp); D2R first drops the unit from a
// client manager's container (+0x128) and resets the local player through 0x14009B360.
struct D2GfxLightStrc;
struct D2HoverTextStrc;
struct D2DrlgActStrc;

struct D2UnitStrc
{
    int dwUnitType;                                  // +0x00
    char _unk0x04[0xA4];
    D2GfxLightStrc* pLight;                          // +0xA8
    char _unk0xB0[0x48];
    D2HoverTextStrc* pHoverText;                     // +0xF8
};

struct D2ClientUnitManagerStrc
{
    char _unk0x00[0x128];
    char tUnits[0x8];                                // +0x128
};

D2ClientUnitManagerStrc* sub_0000000140362360();   // 0x0000000140362360
void sub_00000001400980E0(void* pContainer, D2UnitStrc* const& pUnit);   // 0x00000001400980E0
void sub_00000001400E33F0(D2GfxLightStrc* pLight);   // 0x00000001400E33F0
D2GfxLightStrc* sub_000000014033EE70(D2UnitStrc* pUnit, int a2);   // 0x000000014033EE70
void sub_00000001401935D0(D2UnitStrc* pUnit);   // 0x00000001401935D0
void sub_0000000140107F30(D2UnitStrc* pUnit, int bRelease);   // 0x0000000140107F30
void sub_0000000140198CC0(D2HoverTextStrc* pHoverText);   // 0x0000000140198CC0
void sub_00000001400FEBC0(D2UnitStrc* pUnit);   // 0x00000001400FEBC0
void sub_00000001401A3850(D2UnitStrc* pUnit);   // 0x00000001401A3850
void sub_00000001401C33A0(D2UnitStrc* pUnit);   // 0x00000001401C33A0
void sub_000000014036D620(D2UnitStrc* pUnit);   // 0x000000014036D620
void sub_00000001401CB3C0(D2UnitStrc* pUnit);   // 0x00000001401CB3C0
void sub_000000014034BC00(D2UnitStrc* pUnit);   // 0x000000014034BC00
void sub_00000001401B9ED0(D2UnitStrc* pUnit);   // 0x00000001401B9ED0
void UNITROOM_RemoveUnitFromRoom(D2UnitStrc* hUnit);   // 0x000000014038EFE0
void sub_00000001401BDBA0(D2UnitStrc* pUnit);   // 0x00000001401BDBA0
void sub_0000000140131E30(D2UnitStrc* pUnit);   // 0x0000000140131E30
int sub_000000014008B2D0();   // 0x000000014008B2D0
D2UnitStrc* sub_000000014009A480(int nPlayerId);   // 0x000000014009A480
void sub_000000014009B360(D2UnitStrc* pUnit, int a2);   // 0x000000014009B360
void sub_0000000140349250(D2UnitStrc* pUnit);   // 0x0000000140349250

extern D2DrlgActStrc* gpGlobal_007A0634;   // 0x0000000142A233B0

// 0x000000014009F0C0
void CUNIT_FreeUnit(D2UnitStrc* pUnit)
{
    D2UnitStrc* pKey = pUnit;
    sub_00000001400980E0(sub_0000000140362360()->tUnits, pKey);

    if (pUnit->pLight)
    {
        sub_00000001400E33F0(pUnit->pLight);
        pUnit->pLight = nullptr;
    }

    D2GfxLightStrc* pRoomLight = sub_000000014033EE70(pUnit, 0);
    if (pRoomLight)
    {
        sub_00000001400E33F0(pRoomLight);
    }

    sub_00000001401935D0(pUnit);
    sub_0000000140107F30(pUnit, 0);

    switch (pUnit->dwUnitType)
    {
    case 0:
        if (pUnit->pHoverText)
        {
            sub_0000000140198CC0(pUnit->pHoverText);
            pUnit->pHoverText = nullptr;
        }
        sub_00000001400FEBC0(pUnit);
        sub_0000000140107F30(pUnit, 1);
        break;
    case 1:
        if (pUnit->pHoverText)
        {
            sub_0000000140198CC0(pUnit->pHoverText);
            pUnit->pHoverText = nullptr;
        }
        sub_00000001401A3850(pUnit);
        sub_0000000140107F30(pUnit, 1);
        break;
    case 4:
        sub_00000001401C33A0(pUnit);
        sub_000000014036D620(pUnit);
        sub_000000014034BC00(pUnit);
        break;
    case 2:
        if (pUnit->pHoverText)
        {
            sub_0000000140198CC0(pUnit->pHoverText);
            pUnit->pHoverText = nullptr;
        }
        sub_00000001401CB3C0(pUnit);
        sub_000000014034BC00(pUnit);
        sub_0000000140107F30(pUnit, 1);
        break;
    case 3:
        sub_00000001401B9ED0(pUnit);
        break;
    case 5:
        if (gpGlobal_007A0634)
        {
            UNITROOM_RemoveUnitFromRoom(pUnit);
        }
        sub_000000014034BC00(pUnit);
        break;
    }

    sub_00000001401BDBA0(pUnit);
    sub_0000000140131E30(pUnit);
    if (pUnit == sub_000000014009A480(sub_000000014008B2D0()))
    {
        sub_000000014009B360(nullptr, 0);
    }
    sub_0000000140349250(pUnit);
}
