// 0x000000014009B260  D2Client\src\Unit\CUnit.cpp
// D2R-only: runs 0x14034C880 on the unit, then drops it from the client unit manager's second container (+0x148)
// through 0x1400980E0, as CUNIT_FreeUnit (0x14009F0C0) does for +0x128. Written from the disassembly.

struct D2UnitStrc;

struct D2SkillsManager
{
    char _unk0x00[0x128];
    char tUnits[0x8];                                // +0x128
    char _unk0x130[0x18];
    char tUnits148[0x8];                             // +0x148
};

void sub_000000014034C880(D2UnitStrc* pUnit);   // 0x000000014034C880
D2SkillsManager* sub_0000000140362360();   // 0x0000000140362360
void sub_00000001400980E0(void* pContainer, D2UnitStrc* const& pUnit);   // 0x00000001400980E0

// 0x000000014009B260
void sub_000000014009B260(D2UnitStrc* pUnit)
{
    sub_000000014034C880(pUnit);
    D2SkillsManager* pManager = sub_0000000140362360();
    D2UnitStrc* pKey = pUnit;
    sub_00000001400980E0(pManager->tUnits148, pKey);
}
