#include <cstring>
struct Unit3E5780{int type;unsigned id;int guid;unsigned mode;char p[0x114];unsigned flags;};
struct Game{char p[0x106];unsigned char version;};
struct D2TxtRecord_0000000140254330{char data[0x168];};
D2TxtRecord_0000000140254330* sub_0000000140254330(unsigned char,unsigned); // 0x0000000140254330
void sub_0000000140237A30(Unit3E5780*); // 0x0000000140237A30
// Non-original: qualify the one existing mode read to preserve actual DWORD access; static16bit literal equality captures observed lowword. No extra memoryread or originalvolatile claim.
// Non-original captured mode equality model prevents inferred non-nullness from suppressing the actual fallback ID branch; observed low16 mode comparison.
// 0x000000014038D1E0
void sub_000000014038D1E0(Game* game,Unit3E5780* unit){unsigned mode=unit?static_cast<const volatile unsigned&>(unit->mode):0;static const unsigned short one=1;if(memcmp(&mode,&one,2))return;auto record=sub_0000000140254330(game->version,unit?unit->id:~0u);if(record->data[0x100]){unit->mode=2;auto next=sub_0000000140254330(game->version,unit->id);auto flags=unit->flags;if(next->data[0x85+unit->mode])flags|=2;else flags&=~2u;unit->flags=flags;if(!record->data[0xE2])sub_0000000140237A30(unit);}}

