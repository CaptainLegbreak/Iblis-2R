#include "D2Assert.h"
#include <string.h>
using U64=unsigned long long;
struct Record_140214DE0{char data[0x1c0];};
Record_140214DE0*sub_0000000140214DE0(unsigned char,unsigned); // 0x140214DE0
struct D2DataTablesStrc;struct D2DataTablesSlotStrc{D2DataTablesStrc*pDataTables;void*pUnused;};extern char __ImageBase; // 0x140000000

struct TypesTables{char prefix[0x1370];int count;char gap1374[0xc];int stride;char gap1384[4];unsigned*matrix;};
inline short Short(const char*p){short value;memcpy(&value,p,2);return value;}
// non-original ASLR-safe linker image-base view shares the two actual referenced global address calculations; offsets are the observed data RVAs, not executable bytes or extra operations.
// non-original explicit signed32 row-product snapshot followed by64-bit word-index addition preserves native mixed-width addressing; asymmetrical equivalent2 zero/count guards retained.
// 0x14022CB10
int sub_000000014022CB10(unsigned char version,int id,int target){long long index=target;if(target<0)return 0;D2_ASSERT(version>=1&&version<=3);auto image=reinterpret_cast<unsigned char*>(&__ImageBase);auto slot=reinterpret_cast<D2DataTablesSlotStrc*>(image+0x1e14c40)+version;auto tables=reinterpret_cast<TypesTables*>(slot->pDataTables);if(target>=tables->count)return 0;auto first=sub_0000000140214DE0(version,(unsigned)id);if(!first)return 0;auto second=sub_0000000140214DE0(version,(unsigned)id);if(!second)return 0;int equivalent=Short(second->data+0x12e);if(equivalent<0)return 0;tables=reinterpret_cast<TypesTables*>(slot->pDataTables);int count=tables->count;if(equivalent>=count)return 0;int stride=tables->stride;auto matrix=tables->matrix;U64 word=U64(index)>>5;unsigned mask=reinterpret_cast<const unsigned*>(image+0x165abb0)[(unsigned)index&31];int product=(int)((unsigned)stride*(unsigned)equivalent);if(matrix[(long long)product+word]&mask)return 1;int alternate=Short(first->data+0x130);if(!alternate||alternate>=count)return 0;product=(int)((unsigned)alternate*(unsigned)stride);return(int)(matrix[(long long)product+word]&mask);}
