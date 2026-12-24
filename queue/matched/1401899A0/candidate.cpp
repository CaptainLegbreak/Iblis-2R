// Complete PlrSkills461 and supplied93847 StateAuraEffect; full local VIEW_StartTimedBox Unknown0046ACE0:104 and D2Client.h1255.
#include "D2Assert.h"
// Standard C runtime declaration, Win64 size_t width; same published primary memset operation.
extern "C" void* __cdecl memset(void*, int, unsigned long long);
struct Unit
{
    char prefix[0x1BD];
    unsigned char tableIndex;
};
struct D2UnitStrc;
struct Level
{
    char prefix[0x1F8];
    int id;
};
struct RoomEx
{
    char prefix[0x90];
    Level* level;
};
struct D2ActiveRoomStrc
{
    char prefix[0x18];
    RoomEx* data;
};
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc*); // 0x140237CA0
struct Unit_14020EC20;
struct Entry_14020EC20;
struct StatList;
struct StatRecord;
struct Record_1400DD5D0;
Entry_14020EC20* sub_000000014020EC20(Unit_14020EC20*, int); // 0x14020EC20
Record_1400DD5D0* sub_00000001400DD5D0(unsigned char, int);  // 0x1400DD5D0
int BaseStat(StatList*, int, StatRecord*);       // 0x14020BB00
struct Record_1401B7560;
struct SkillRow
{
    char prefix[0x80];
    int auraLen;
};
Record_1401B7560* sub_0000000140067390(unsigned char, int); // 0x140067390
struct Object_1401B5340;
int sub_000000014028D240(unsigned char, Object_1401B5340*, int, int, int); // 0x14028D240
struct D2ClientTimedBoxStrc
{
    int bActive, nValue;
    unsigned char nColor[4];
    int nFadeIn, nFadeOut, nHold, nTotal, nTick, nAngle, nLevelId, bLocked;
};
extern D2ClientTimedBoxStrc gtTimedBox; // 0x141DE56C8
inline unsigned char Version(Unit* u)
{
    { if (!(u)) return 0; return u->tableIndex; }
}
inline int Value(unsigned char v, StatList* l, int stat)
{
    if (!l)
        return 0;
    auto r = sub_00000001400DD5D0(v, stat);
    if (!r)
        return 0;
    return BaseStat(l, stat << 16, reinterpret_cast<StatRecord*>(r));
}
inline void StartTimedBox(int fadeIn, int hold, int fadeOut, int level, int force)
{
    if (gtTimedBox.bLocked && !force)
        return;
    memset(&gtTimedBox, 0, sizeof(gtTimedBox));
    gtTimedBox.bActive = 1;
    D2_ASSERT(fadeIn);
    gtTimedBox.nFadeIn = fadeIn;
    gtTimedBox.nHold = hold;
    if (!fadeOut)
        fadeOut = 25;
    gtTimedBox.nFadeOut = fadeOut;
    gtTimedBox.nTotal = fadeIn + hold + fadeOut;
    gtTimedBox.nLevelId = level;
}
// Constant fadeIn5 satisfies the primary assertion; no runtime assertion exists at this inlined call site.
// 0x1401899A0
void sub_00000001401899A0(Unit* u, int state)
{
    auto data = UNITS_GetRoom(reinterpret_cast<D2UnitStrc*>(u));
    if (!data)
        return;
    auto list = reinterpret_cast<StatList*>(sub_000000014020EC20(reinterpret_cast<Unit_14020EC20*>(u), state));
    if (!list)
        return;
    auto tableIndex = Version(u);
    int skill = Value(tableIndex, list, 350);
    int level = Value(tableIndex, list, 351);
    auto row = reinterpret_cast<SkillRow*>(sub_0000000140067390(tableIndex, skill));
    if (!row)
        return;
    int value = sub_000000014028D240(tableIndex, reinterpret_cast<Object_1401B5340*>(u), row->auraLen, skill, level);
    int levelId = data->data->level->id;
    StartTimedBox(5, value * 3 / 5, value * 2 / 5, levelId, 0);
}
