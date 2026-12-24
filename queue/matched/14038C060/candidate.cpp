// Source: Iblis-Codex MonsterMode.cpp1789; modern secondary-record getter
// and chart flag offset corroborated by the source-identified retail caller.
struct Unit_14038C060 { int type; int classId; char gap[0x1BD-8]; unsigned char version; };
struct Record_1400670E0 { char aData[0x1FC]; };
Record_1400670E0* sub_00000001400670E0(unsigned char nVersion, int nId); // 0x00000001400670E0
// Full source callback-record extent; existing matched callers expose only its update/end prefix.
struct ModeEntry_14038C060 { void* start; void* update; void* end; int schedule; };
extern ModeEntry_14038C060 g_0000000141573290; // 0x0000000141573290
extern ModeEntry_14038C060 g_00000001415732B0; // 0x00000001415732B0
extern ModeEntry_14038C060 g_00000001415732D0[16]; // 0x00000001415732D0
extern ModeEntry_14038C060 g_00000001415733B0; // 0x00000001415733B0
extern ModeEntry_14038C060 g_00000001415734D0; // 0x00000001415734D0
extern ModeEntry_14038C060 g_00000001415734F0; // 0x00000001415734F0
extern ModeEntry_14038C060 g_0000000141573510; // 0x0000000141573510
// 0x000000014038C060
ModeEntry_14038C060* sub_000000014038C060(Unit_14038C060* unit, int mode)
{
    if (!unit || unit->type != 1) return 0;
    const int classId = unit->classId;
    Record_1400670E0* record = sub_00000001400670E0(unit->version, classId);
    if (!record) return 0;
    if (mode < 0 || mode >= 16) return 0;
    if (record->aData[0x1F9]) {
        switch (classId) {
        case 403:
            if (mode == 4) return &g_00000001415734F0;
            if (mode == 5) return &g_00000001415734F0;
            if (mode == 9) return &g_0000000141573510;
            if (mode == 8) return &g_0000000141573510;
            break;
        case 417: case 418:
            if (mode == 11) return &g_00000001415734D0;
            break;
        case 243: case 333: case 705:
            if (mode == 11) return &g_0000000141573290;
            if (mode == 10) return &g_00000001415732B0;
            break;
        case 543:
            if (mode == 10) return &g_00000001415733B0;
            break;
        case 544: case 570: case 709:
            if (mode == 10) return &g_00000001415733B0;
            break;
        }
    }
    return &g_00000001415732D0[mode];
}
