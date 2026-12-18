// Dungeon.cpp: asserts the value at +0x80 is 0, then runs 0x140328880 on the second argument's member at +0x18.
// Written from the disassembly.
#include "D2Assert.h"

struct D2DetailedAssertSite
{
    const char* szFile;
    int nLine;
    const char* szExpression;
    const char* szTitle;
    const char* szDetails;
};
bool D2_ReportAssertMessage(D2DetailedAssertSite* pSite, const char* szFormat, ...);   // 0x0000000140078E50
// iblis: differs an assert with a message carries the detailed five-field record, not D2AssertSite

struct sub_00000001402F0630_Object
{
    char _unk0x00[0x80];
    int fClient;                                     // +0x80
};

struct sub_00000001402F0630_Arg
{
    char _unk0x00[0x18];
    void* p18;                                       // +0x18
};

void sub_0000000140328880(void* pObject);   // 0x0000000140328880

// 0x00000001402F0630
void sub_00000001402F0630(sub_00000001402F0630_Object* pObject, sub_00000001402F0630_Arg* pArg)
{
    if (pObject->fClient)
    {
        if ([](...) -> bool
        {
#line 1049 "D2Common\\src\\Dungeon\\Dungeon.cpp"
            static D2DetailedAssertSite site = { __FILE__, __LINE__, "\"Only servers should use DungeonTestRoomCanUnTile.\"", "Assertion Failed", "BC_ASSERT: !ptAct->fClient" };
            return D2_ReportAssertMessage(&site, "Only servers should use DungeonTestRoomCanUnTile.");
        }())
            __debugbreak();
    }
    sub_0000000140328880(pArg->p18);
}
