#include <cstdint>

struct Unit;struct D2UnitStrc;struct Widget;
bool sub_00000001400A03E0(int); // 0x00000001400A03E0
Widget* sub_00000001401EBEC0(); // 0x00000001401EBEC0
Unit* sub_0000000140073B10(int); // 0x0000000140073B10
Unit* sub_000000014028A2A0(Unit*); // 0x000000014028A2A0
unsigned char sub_00000001401EA0F0(Widget*); // 0x00000001401EA0F0
// iblis: differs actual full AL return is consumed as tab values2/3/4 here, preserving observed physical unsigned-byte ABI rather than historical bool view.
struct Optional{int value;bool engaged;};
struct Request_14016B530;
bool sub_000000014016B530(uint8_t nSlot, Unit* pTarget, Request_14016B530* pRequest);   // 0x000000014016B530
int GetItemCode(Unit*); // 0x000000014026E470
extern int g_PlayerIndex; // 0x0000000141EBE5EC
// Non-original tab/optional source names; actual guarded UI branches.
// 0x000000014016B420
bool sub_000000014016B420(Unit*unit){if(!sub_00000001400A03E0(25)){if(!sub_00000001400A03E0(24))return false;auto widget=sub_00000001401EBEC0();auto player=sub_0000000140073B10(g_PlayerIndex);if(!sub_000000014028A2A0(player)||!widget)return false;switch(sub_00000001401EA0F0(widget)){case 2:case 3:case 4:break;default:return false;}}Optional value;value.engaged=false;if(!sub_000000014016B530(3, unit, (Request_14016B530*)&value))return false;if(GetItemCode(unit)==0x20786f62)return false;return true;}


