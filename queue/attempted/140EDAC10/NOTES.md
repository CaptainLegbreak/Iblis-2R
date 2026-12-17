
## 2r-lanes0406-esk (esk), 2026-12-17 05:55:01

Three scratch compiles. Initial ordinary helper remains outlined63B, while native has no calls. Forced real Select helper inline yields396B vs359 and introduces savedRBX; in/out caller-local index reference variant inert396. No source identity established. Original-image SHA25688ea02724b7681cdeb79706de7f5af45e33e7306b2a8251c83086fbaba821e4c, mandatory runner, no recovered pages.

Inferred segmented-record address selection: mode1 uses logical index; other modes map firstCount4-byte elements then6-byte elements, all unsigned32 wrap. Walk length segments, contiguous record when recordcount==logical length, otherwise consume nonzero mask entries at actual mask stride; return selected record address at actual record stride. Missing segment returns actual global sentinel address, no invented data. Record16 contains pointer/count/stride, only observed header pointer/count fields declared. Native mask counters startUINTMAX and remaining=index+1; no bounds checks manufactured.

Current source records savedRBX, indexR10D/thresholdR11D; native remains leaf, indexECX/thresholdR10D/record-headerR11. Extra initial index copy and live header force RBX and restores at every return. Mask-header indexed field loads use different address/register grouping too. Not a sole37-byte padding issue. Need actual header/selection accessor or argument value boundary, not fake register clobbers/padding. In/out index only mutates local dead on return and is explicitly labelled, no external ABI/storage change; earlier value form equally faithful and contained in tries. No asm/barriers/volatile/flags.
No numeric distance was produced, so the tool created no best.cpp. The value-index form from receipt2 is restored (in/out reference was inert). Complete faithful396 source follows for the next agent; no object/disassembly is included.
```cpp
struct Record_EDAC10{unsigned char*data;unsigned int count,stride;};
struct Records_EDAC10{Record_EDAC10*data;};
struct Lengths_EDAC10{unsigned int*data;unsigned int count;};
extern unsigned char g_0000000141D38150[]; // 0x0000000141D38150
__forceinline unsigned char*Select_EDAC10(unsigned int index,const Records_EDAC10*records,const Records_EDAC10*masks,const Lengths_EDAC10*lengths){unsigned int segment=0;for(;segment<lengths->count;++segment){auto length=lengths->data[segment];if(index<length){auto record=&records->data[segment];if(record->count==length)return record->data+(unsigned int)(index*record->stride);auto mask=&masks->data[segment];unsigned int position=~0u,remaining=index+1;auto stride=mask->stride;auto data=mask->data;while(remaining){++position;if(data[(unsigned int)(position*stride)])--remaining;}return record->data+(unsigned int)(position*record->stride);}index-=length;}return g_0000000141D38150;}
// Non-original inferred segmented-record address query. Mode1 selects the logical index directly; other modes map initial4-byte elements and following6-byte elements before segment selection. Count/stride products and increments wrap unsigned32 as native. Mask selection consumes the required nonzero entries without invented bounds/guards; sentinel address is actual observed global.
// 0x0000000140EDAC10
unsigned char*sub_0000000140EDAC10(unsigned int index,unsigned int firstCount,int mode,const Records_EDAC10*records,const Records_EDAC10*masks,const Lengths_EDAC10*lengths){if(mode==1)return Select_EDAC10(index,records,masks,lengths);unsigned int firstBytes=firstCount*4;if(index<firstBytes)index>>=2;else index=(index-firstBytes)/6+firstCount;return Select_EDAC10(index,records,masks,lengths);}



```
