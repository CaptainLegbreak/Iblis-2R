#include <cstring>
struct Unit3E5780{int type;unsigned id;int guid;unsigned mode;char p[0x114];unsigned flags;};
struct Game{char p[0x106];unsigned char version;};
struct D2TxtRecord_000000014029C050{char data[0x168];};
D2TxtRecord_000000014029C050* sub_000000014029C050(unsigned char,unsigned); // 0x000000014029C050
void sub_000000014027E980(Unit3E5780*); // 0x000000014027E980
// Non-original: qualify the one existing mode read to preserve actual DWORD access; static16bit literal equality captures observed lowword. No extra memoryread or originalvolatile claim.
// Non-original captured mode equality model prevents inferred non-nullness from suppressing the actual fallback ID branch; observed low16 mode comparison.
// 0x00000001403E5780
void sub_00000001403E5780(Game* game,Unit3E5780* unit){unsigned mode=unit?static_cast<const volatile unsigned&>(unit->mode):0;static const unsigned short one=1;if(memcmp(&mode,&one,2))return;auto record=sub_000000014029C050(game->version,unit?unit->id:~0u);if(record->data[0x100]){unit->mode=2;auto next=sub_000000014029C050(game->version,unit->id);auto flags=unit->flags;if(next->data[0x85+unit->mode])flags|=2;else flags&=~2u;unit->flags=flags;if(!record->data[0xE2])sub_000000014027E980(unit);}}

