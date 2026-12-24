#include <cstdint>

struct Unit;struct D2UnitStrc;struct Widget;
extern bool g_0000000141DDF000[];   // 0x0000000141DDF000
inline bool IsFeatureEnabled(int nId) { return g_0000000141DDF000[nId]; }
Widget* sub_00000001401A98F0(); // 0x00000001401A98F0
Unit* sub_000000014006B290(int); // 0x000000014006B290
Unit* sub_0000000140243190(Unit*); // 0x0000000140243190
unsigned char sub_00000001401A79E0(Widget*); // 0x00000001401A79E0
// iblis: differs actual full AL return is consumed as tab values2/3/4 here, preserving observed physical unsigned-byte ABI rather than historical bool view.
struct Optional{int value;bool engaged;};
struct Request_14013D160;
bool sub_000000014013D160(uint8_t nSlot, Unit* pTarget, Request_14013D160* pRequest);   // 0x000000014013D160
int ITEMS_GetBaseCode(Unit*); // 0x00000001402275A0
extern int g_PlayerIndex; // 0x0000000141DD2314
// Non-original tab/optional source names; actual guarded UI branches.
// 0x000000014013D030
bool sub_000000014013D030(Unit*unit){if(!IsFeatureEnabled(25)){if(!IsFeatureEnabled(24))return false;auto widget=sub_00000001401A98F0();auto player=sub_000000014006B290(g_PlayerIndex);if(!sub_0000000140243190(player)||!widget)return false;switch(sub_00000001401A79E0(widget)){case 2:case 3:case 4:break;default:return false;}}Optional value;value.engaged=false;if(!sub_000000014013D160(3, unit, (Request_14013D160*)&value))return false;if(ITEMS_GetBaseCode(unit)==0x20786f62)return false;return true;}


