// Source by chat 2r-lanes0709-esk (esk), released as a near miss; it matches since match.py learned more of what link-time code generation does.
#include "D2Assert.h"
struct Game {char pad[0x106];unsigned char version;};
struct Object {char pad[0x2e0];Game* game;unsigned char current;unsigned char previous;};
struct Tables {char pad[0x108];int count;};
struct D2DataTablesSlotStrc {Tables* pDataTables;void* pUnused;};
extern D2DataTablesSlotStrc g_aDataTables[4]; // 0x0000000141E14C40
// iblis: differs typed table count108 view.
inline int Count(Game* game){auto version=game->version;D2_ASSERT(version>=1 && version<=3);return g_aDataTables[version].pDataTables->count;}
// 0x00000001403332D0
void sub_00000001403332D0(Object* object,unsigned char index) {
 D2_ASSERT(object);D2_ASSERT(object->game);
 D2_ASSERT(index<Count(object->game));
 object->previous=object->current;object->current=index;
}
