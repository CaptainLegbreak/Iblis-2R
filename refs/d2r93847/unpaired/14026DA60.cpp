// 0x000000014026DA60  D2Client\src\Game\BVT\ProcessWarlockBVT.cpp
// D2R-only (Warlock build verification test). Finds a monster (class 0x15) near the local player, runs the console
// command "setbinddemonchance 101", then hands the monster's type and class to 0x140248DF0. The command string is a
// growable string with a 0x100-byte inline buffer (capacity's top bit: inline), passed by value.
#include "D2Assert.h"

struct D2UnitStrc;
struct D2ActiveRoomStrc;

struct BVTString
{
    char* pData;                                       // +0x00
    unsigned long long nLength;                        // +0x08
    unsigned long long nCapacity;                      // +0x10
    void* aBuffer[0x20];                               // +0x18, the inline characters
};

void sub_0000000140076210_Reserve(BVTString* pString, unsigned long long nCapacity);   // 0x0000000140076210
int sub_000000014008B2D0_GetLocalPlayerId();   // 0x000000014008B2D0
D2UnitStrc* sub_000000014009A480_GetPlayer(int nUnitId);   // 0x000000014009A480
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014034B440
D2UnitStrc* UNITFINDS_FindUnitInNeighboredRooms(D2ActiveRoomStrc* pRoom, int nUnitType, int nClassId);   // 0x00000001403B24B0
int UNITS_GetUnitType(D2UnitStrc* pUnit);   // 0x000000014034B9D0
void sub_0000000140092400_ExecuteCommand(BVTString* pCommand);   // 0x0000000140092400
int UNITS_GetUnitClassId(D2UnitStrc* pUnit, const char* szFile, int nLine);   // 0x0000000140349860
void sub_0000000140248DF0(int nUnitType, int nClassId, int nValue);   // 0x0000000140248DF0

extern "C" void* __cdecl memcpy(void* pDest, const void* pSrc, unsigned long long nSize);
#pragma intrinsic(memcpy)

// 0x000000014026DA60
void sub_000000014026DA60_Run(void* pContext)
{
    D2UnitStrc* pMonster = UNITFINDS_FindUnitInNeighboredRooms(UNITS_GetRoom(sub_000000014009A480_GetPlayer(sub_000000014008B2D0_GetLocalPlayerId())), 1, 0x15);
#line 92 "D2Client\\src\\Game\\BVT\\ProcessWarlockBVT.cpp"
    D2_ASSERT(pMonster);
#line 93 "D2Client\\src\\Game\\BVT\\ProcessWarlockBVT.cpp"
    D2_ASSERT(UNITS_GetUnitType(pMonster) == 1);

    {
        BVTString tCommand;
        tCommand.pData = reinterpret_cast<char*>(tCommand.aBuffer);
        tCommand.nLength = 0;
        tCommand.nCapacity = 0x80000000000000FF;
        reinterpret_cast<char*>(tCommand.aBuffer)[0] = '\0';
        sub_0000000140076210_Reserve(&tCommand, 22);
        memcpy(tCommand.pData, "setbinddemonchance 101", 22);
        tCommand.pData[22] = '\0';
        tCommand.nLength = 22;
        sub_0000000140092400_ExecuteCommand(&tCommand);
    }

#line 96 "D2Client\\src\\Game\\BVT\\ProcessWarlockBVT.cpp"
    const int nClassId = UNITS_GetUnitClassId(pMonster, __FILE__, __LINE__);
    const int nUnitType = UNITS_GetUnitType(pMonster);
    sub_0000000140248DF0(nUnitType, nClassId, 1);
}
