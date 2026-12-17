
## 2r-lanes0709-esk (esk), 2026-12-16 21:20:10

170raw163normalized vs173; bitmap helper. Original precomputesbyteoffset with separate LEA scale4 and independent bitmask index; candidate foldswordscale into bothmemory operands and chooses reversed bit/wordregs. Unsignedword array versus byte-buffer view cast and explicit64-bitmaskindex inert. Globals andalltables fields recovered; canonical sameimagebase addressing automatically emitted, no __ImageBase/manual addressing used. Source layouts need original bitmap accessortype.

```cpp
#include "D2Assert.h"
struct Unit {int type;char pad[0x1b9];unsigned char version;};
struct Tables {char pad[0x2d0];int count;char pad2d4[0x9c];const char* normal;const char* monster;};
struct D2DataTablesSlotStrc {Tables* pDataTables;void* pUnused;};
extern D2DataTablesSlotStrc g_aDataTables[4]; // 0x0000000141E14C40
// iblis: differs typed view of proved count2D0 and bitarrays370/378.
extern unsigned g_dwBitMasks[32]; // 0x000000014165ABB0
// 0x000000014029D850
unsigned sub_000000014029D850(Unit* unit,int index) {
 if(index<0)return 0;
 D2_ASSERT(unit && unit->version>=1 && unit->version<=3);
 auto tables=g_aDataTables[unit->version].pDataTables;
 if(index>=tables->count)return 0;
 auto bit=static_cast<unsigned long long>(index)&31;
 auto offset=(static_cast<unsigned long long>(index)>>5)*sizeof(unsigned);
 auto mask=g_dwBitMasks[bit];
 if(unit->type==1)return *reinterpret_cast<const unsigned*>(tables->monster+offset)&mask;
 return *reinterpret_cast<const unsigned*>(tables->normal+offset)&mask;
}

```
