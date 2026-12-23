#include "D2Assert.h"
// Actual DataTbls BuildStateList primary722/739, modern68B state rows and owned ushort-vector result.
using Size=unsigned long long;
struct Array {
 unsigned short*data;Size size;Size capacity:63;Size notOwned:1;
 __forceinline Array():data(nullptr),size(0),capacity(0),notOwned(0){}
 __forceinline void Append(const unsigned short&value);
};
void sub_000000014024BD10(Array*,Size); // 0x000000014024BD10
struct StateRow{unsigned char prefix[16],nStateFlags[8],tail[68-24];};
struct StateRows{StateRow*data;Size size,capacity;};
struct D2DataTables{unsigned char before[0x2C8];StateRows states;};
struct D2DataTablesSlotStrc{D2DataTables*tables;void*other;};
extern D2DataTablesSlotStrc g_aDataTables[]; // 0x0000000141E14C40
__forceinline D2DataTables* DATATBLS_GetDataTables(unsigned char version){D2_ASSERT(version>=1&&version<=3);return g_aDataTables[version].tables;}
// Explicit Win64 numeric identity view of a reference's element-relative index, avoiding unrelated-pointer subtraction.
// Both addresses are canonical user-object addresses and ushort-aligned; signed difference fits64bits, arithmetic>>1 gives the actual alias index.
__forceinline void Array::Append(const unsigned short&value){
 Size relative=(Size)(((__int64)(Size)&value-(__int64)(Size)data)>>1);
 if(size==capacity)sub_000000014024BD10(this,capacity+1);
 unsigned short*dest=data+size;
 unsigned short copied;
 if(relative<size)copied=data[relative];else copied=value;
 *dest=copied;
 ++size;
}
extern const int g_dwBitMasks[]; // 0x000000014165ABB0
// 0x00000001402470A0
Array sub_00000001402470A0(unsigned char version,int flag){
 auto tables=DATATBLS_GetDataTables(version);
 Array result;sub_000000014024BD10(&result,tables->states.size);
 for(Size i=0;i<tables->states.size;++i){if(tables->states.data[i].nStateFlags[flag>>3]&g_dwBitMasks[flag&7]){unsigned short index=(unsigned short)i;result.Append(index);}}
 return result;
}

