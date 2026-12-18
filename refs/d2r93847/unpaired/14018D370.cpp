// 0x000000014018D370  Source/D2Client/Game/TargetingController.cpp
// D2R-only (controller targeting): whether the player in a slot has a target the controller accepts: needs the
// controller's current entry (0x14018D960), then rejects only result 3 of 0x14018E390 while 0x140117D20(0) is 0x172.

struct D2UnitStrc;
struct TargetingController;
struct TargetingEntry;

TargetingEntry* sub_000000014018D960(TargetingController* pController);   // 0x000000014018D960
D2UnitStrc* sub_000000014009A480_GetPlayer(int nUnitId);   // 0x000000014009A480
int sub_0000000140117D20(int nArg);   // 0x0000000140117D20
int sub_000000014018E390(TargetingController* pController, D2UnitStrc* pPlayer, TargetingEntry* pEntry);   // 0x000000014018E390

// 0x000000014018D370
bool sub_000000014018D370(TargetingController* pController, int nPlayer)
{
    TargetingEntry* pEntry = sub_000000014018D960(pController);
    if (!pEntry)
    {
        return false;
    }

    D2UnitStrc* pPlayer = sub_000000014009A480_GetPlayer(nPlayer);
    int nMode = sub_0000000140117D20(0);
    if (sub_000000014018E390(pController, pPlayer, pEntry) == 3 && nMode == 0x172)
    {
        return false;
    }

    return true;
}
