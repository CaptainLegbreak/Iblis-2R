// Source: Iblis-Codex MonsterMode.cpp1789; modern secondary-record getter
// and chart flag offset corroborated by the source-identified retail caller.
struct Unit_1403E4600 { int type; int classId; char gap[0x1BD-8]; unsigned char version; };
struct Record_14006CAE0 { char aData[0x1FC]; };
Record_14006CAE0* sub_000000014006CAE0(unsigned char nVersion, int nId); // 0x000000014006CAE0
// Full source callback-record extent; existing matched callers expose only its update/end prefix.
struct ModeEntry_1403E4600 { void* start; void* update; void* end; int schedule; };
extern ModeEntry_1403E4600 g_000000014164D2A0; // 0x000000014164D2A0
extern ModeEntry_1403E4600 g_000000014164D2C0; // 0x000000014164D2C0
extern ModeEntry_1403E4600 g_000000014164D2E0[16]; // 0x000000014164D2E0
extern ModeEntry_1403E4600 g_000000014164D3C0; // 0x000000014164D3C0
extern ModeEntry_1403E4600 g_000000014164D4E0; // 0x000000014164D4E0
extern ModeEntry_1403E4600 g_000000014164D500; // 0x000000014164D500
extern ModeEntry_1403E4600 g_000000014164D520; // 0x000000014164D520
// iblis: differs from partial caller declarations: complete source-known Unit/32-byte callback-record views.
// 0x00000001403E4600
ModeEntry_1403E4600* sub_00000001403E4600(Unit_1403E4600* unit, int mode)
{
    if (!unit || unit->type != 1) return 0;
    const int classId = unit->classId;
    Record_14006CAE0* record = sub_000000014006CAE0(unit->version, classId);
    if (!record) return 0;
    if (mode < 0 || mode >= 16) return 0;
    if (record->aData[0x1F9]) {
        switch (classId) {
        case 403:
            if (mode == 4) return &g_000000014164D500;
            if (mode == 5) return &g_000000014164D500;
            if (mode == 9) return &g_000000014164D520;
            if (mode == 8) return &g_000000014164D520;
            break;
        case 417: case 418:
            if (mode == 11) return &g_000000014164D4E0;
            break;
        case 243: case 333: case 705:
            if (mode == 11) return &g_000000014164D2A0;
            if (mode == 10) return &g_000000014164D2C0;
            break;
        case 543:
            if (mode == 10) return &g_000000014164D3C0;
            break;
        case 544: case 570: case 709:
            if (mode == 10) return &g_000000014164D3C0;
            break;
        }
    }
    return &g_000000014164D2E0[mode];
}
