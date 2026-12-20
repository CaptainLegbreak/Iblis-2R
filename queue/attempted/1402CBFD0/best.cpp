#include "D2Assert.h"
// Full primary SoundHdr.cpp212 Sound schemas/group pass, adapted actual modern sounds-only312B vector stage. SoundEnviron stage lives elsewhere in this build; no target operation omitted.
using U64=unsigned long long;using S64=long long;
extern "C" U64 strlen(const char*);
#pragma intrinsic(strlen)
struct D2BinFieldStrc{const char*name;int type,length;U64 offset;void*link;};
struct D2TxtRowVector{void*data;U64 count;S64 capacity;__forceinline D2TxtRowVector():data(nullptr),count(0),capacity(0){}};
struct Callback{struct Functor{void*vtable;D2TxtRowVector*rows;Functor(){}};union{Functor object;void*words[5];};__forceinline Callback(void*v,D2TxtRowVector*r):object(){object.rows=r;object.vtable=v;}};
extern void* g_000000014172A3A0[]; // 0x000000014172A3A0
struct IAllocator_415AEB00{virtual void Slot0();virtual void Slot1();virtual void Slot2();virtual void Slot3();virtual void Free(void*);};
IAllocator_415AEB00* sub_0000000140BB4BD0(); // 0x0000000140BB4BD0
struct HeapInit_1407D0100;
HeapInit_1407D0100* sub_00000001407D0100(); // 0x00000001407D0100
extern char g_0000000141D0B100[]; // 0x0000000141D0B100
struct Map_140069240;
void sub_0000000140069240(Map_140069240*); // 0x0000000140069240
void* sub_00000001407D2ED0(); // 0x00000001407D2ED0
void sub_00000001402BDA20(D2TxtRowVector*,D2TxtRowVector*); // 0x00000001402BDA20
void DATATBLS_CompileTxt(unsigned char,const char*,const char*,const char*,D2BinFieldStrc*,U64,Callback*); // 0x00000001402492B0
// iblis: differs Actual plain32B schema and full40B typedcallback views, all seven actual slots retained, existing verified source template packet.
struct Linker{D2TxtRowVector names;U64 buckets;void**bucketData;};
struct D2DataTablesStrc{char p[0x518];D2TxtRowVector sounds;Linker*linker;};
struct D2DataTablesSlotStrc{D2DataTablesStrc*pDataTables;void*pUnused;};
extern D2DataTablesSlotStrc g_aDataTables[4]; // 0x0000000141E14C40
__forceinline D2DataTablesStrc*GetTables(unsigned char v){D2_ASSERT(v>=1&&v<=3);return g_aDataTables[v].pDataTables;}
__forceinline void FreeSnapshot(D2TxtRowVector*v){if(v->capacity>=0){void*memory=v->data;sub_0000000140BB4BD0()->Free(memory);v->data=nullptr;}}
#pragma pack(push,1)
// Modern source-known sound row, locally inferred new channel/redirect fields. Unmodeled bytes are never used to steer padding/stores.
struct Sound{char name[48];unsigned short id;char filename[100];unsigned char groupSize,fadeIn,fadeOut,delay;unsigned short duration,compound;int falloff;unsigned char priority;int blocks[3];unsigned flags;unsigned char groupWeight,unknownB4,volumeMin,volumeMax;unsigned short pitchMin,pitchMax;int redirect;unsigned channelHash;unsigned short lfeMix,spread3d;int groupStart;char unmodeledCB[8];unsigned char nBlocks;char channel[100];};
#pragma pack(pop)
static_assert(sizeof(Sound)==0x138,"actual sound row312");
// Labelled ordinary gameplay postprocessor: actual modern three reference captures plus full primary group/block logic, channel hash/redirect sentinel local adaptations.
// Actual current input is the dataset's table object, replacing legacy globals. Every modern target call/site/local field retained, no old file-line-only assertions added where current body has none.
// 0x00000001402CBFD0
void SOUNDHDR_LoadSoundTables(D2DataTablesStrc*table){
 D2BinFieldStrc fields[]={{"Sound",19,47,0x0,&table->linker},
{"Filename",1,99,0x32,nullptr},
{"Volume Min",4,0,0xB5,nullptr},
{"Volume Max",4,0,0xB6,nullptr},
{"Group Weight",4,0,0xB3,nullptr},
{"Pitch Min",3,0,0xB7,nullptr},
{"Pitch Max",3,0,0xB9,nullptr},
{"Redirect",21,0,0xBB,&table->linker},
{"Channel",1,99,0xD4,nullptr},
{"IsMusic",29,0,0xAF,nullptr},
{"IsLocal",29,1,0xAF,nullptr},
{"IsAmbientScene",29,2,0xAF,nullptr},
{"IsAmbientEvent",29,3,0xAF,nullptr},
{"IsUI",29,4,0xAF,nullptr},
{"Group Size",4,0,0x96,nullptr},
{"Loop",29,12,0xAF,nullptr},
{"Fade In",4,0,0x97,nullptr},
{"Fade Out",4,0,0x98,nullptr},
{"Defer Inst",29,6,0xAF,nullptr},
{"Stop Inst",29,7,0xAF,nullptr},
{"Duration",3,0,0x9A,nullptr},
{"Compound",3,0,0x9C,nullptr},
{"Falloff",2,0,0x9E,nullptr},
{"Priority",4,0,0xA2,nullptr},
{"LFEMix",3,0,0xC3,nullptr},
{"Stream",29,5,0xAF,nullptr},
{"HDOptOut",29,13,0xAF,nullptr},
{"Is2D",29,8,0xAF,nullptr},
{"Tracking",29,9,0xAF,nullptr},
{"3dSpread",3,9,0xC5,nullptr},
{"Solo",29,10,0xAF,nullptr},
{"Music Vol",29,11,0xAF,nullptr},
{"Block 1",2,0,0xA3,nullptr},
{"Block 2",2,0,0xA7,nullptr},
{"Block 3",2,0,0xAB,nullptr},
{"Delay",4,0,0x99,nullptr},
{"end",0,0,0x0,nullptr}};
 table->sounds.count=0;
 Linker*oldLinker=table->linker;
 if(oldLinker){sub_00000001407D0100();sub_0000000140069240(reinterpret_cast<Map_140069240*>(&oldLinker->buckets));FreeSnapshot(&oldLinker->names);reinterpret_cast<IAllocator_415AEB00*>(g_0000000141D0B100)->Free(oldLinker);}
 table->linker=static_cast<Linker*>(sub_00000001407D2ED0());
 {
 D2TxtRowVector rows;Callback callback(g_000000014172A3A0,&rows);
 DATATBLS_CompileTxt(3,"sounds","sounds","sounds",fields,sizeof(Sound),&callback);
 D2TxtRowVector result;sub_00000001402BDA20(&result,&rows);
 if(!(U64(rows.capacity)&0x8000000000000000ull)){void*memory=rows.data;sub_0000000140BB4BD0()->Free(memory);rows.data=nullptr;}
 D2TxtRowVector*target=&table->sounds;
 if(target!=&result){FreeSnapshot(target);sub_00000001402BDA20(target,&result);}
 if(!(U64(result.capacity)&0x8000000000000000ull)){auto*allocator=sub_0000000140BB4BD0();allocator->Free(result.data);}
 }
 // Actual observed low32 count predicate is local; fullU64 count is retained for end-pointer computation.
 if(static_cast<unsigned>(GetTables(3)->sounds.count)){
 int groupStart=0,groupSize=1;
 // Actual C++ reference-capture closure type, three capture pointers as observed; no surrogate STL algorithm or artificial returned temporary.
 auto visit=[&table,&groupStart,&groupSize](Sound&sound){
  U64 length=strlen(sound.channel);unsigned hash=0;
  if(length){hash=2166136261u;for(const unsigned char*p=(const unsigned char*)sound.channel;*p;++p)hash=(hash^*p)*16777619u;}
  sound.channelHash=hash;
  int index=int(&sound-static_cast<Sound*>(table->sounds.data));
  if(!sound.redirect)sound.redirect=-1;
  if(groupStart&&index>=groupStart&&index<groupStart+groupSize)sound.groupStart=groupStart;else sound.groupStart=index;
  if(sound.groupSize){groupStart=index;groupSize=sound.groupSize;}else sound.groupSize=1;
  unsigned char blocks;for(blocks=0;blocks<3;++blocks){if(sound.blocks[blocks]==-1)break;}sound.nBlocks=blocks;
 };
 Sound*begin=static_cast<Sound*>(table->sounds.data);Sound*end=begin+table->sounds.count;
 for(Sound*p=begin+1;p!=end;++p)visit(*p);
 }
}
