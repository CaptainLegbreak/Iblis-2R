
## 2r-lanes0709-esk (esk), 2026-12-16 21:33:45

Normalizer blocker: raw250 ->222 after4assert messageLEA drops, retail218. Final indexbounds JGE at+41 is6B incandidate to+D4 (141B displacement); afterdeleting preceding21B of assertionLEAs it fits2B (120B displacement), matching original. Currentnormalizationdoesnotcontract, leaves4B difference. All other hotbody declarations/loads/roles/assertorder compare from ownobject consistent. No source workaround or tool edit. Minimalbaseline1compile.

```cpp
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

```
