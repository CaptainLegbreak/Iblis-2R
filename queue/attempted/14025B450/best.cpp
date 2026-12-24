// iblis: std:c++17
#include "D2Assert.h"
// Full primary LvlTbls1171 Automap conversion, with actual modern engine32-byte output-vector lifetime.
using Size=unsigned long long;
extern "C" int strcmp(const char*,const char*);
extern "C" void* memcpy(void*,const void*,Size);
#pragma intrinsic(strcmp)
// Standard placement-new definition for this header-light unit; no allocation or added object state.
inline void*operator new(Size,void*memory)noexcept{return memory;}
struct Field{const char*name;int type,length;Size offset;void*link;};
struct Raw{char level[16],tile[8];unsigned char style,start,end;int cels[4];};
struct MapRecord{int level,tile;unsigned char style,start,end;int cels[4];int count;};
static_assert(sizeof(Raw)==44&&sizeof(MapRecord)==32,"source record layouts");
struct IAllocator_415AEB00;
struct AllocatorVTable{void*slot0;void*(*Alloc)(IAllocator_415AEB00*,Size,Size);void*slots[2];void(*Free)(IAllocator_415AEB00*,void*);};
struct IAllocator_415AEB00{AllocatorVTable*pVtbl;};
IAllocator_415AEB00*sub_0000000140B3AC60(); // 0x0000000140B3AC60
struct Rows{
 Raw*data;Size size;long long capacity;
 __forceinline Rows():data(nullptr),size(0),capacity(0){}
 Rows(Rows&&); // 0x000000014025D810
 __forceinline ~Rows(){if(!(capacity&0x8000000000000000)){void*memory=data;auto a=sub_0000000140B3AC60();a->pVtbl->Free(a,memory);data=nullptr;}}
};
struct Callback{
 struct Functor{void*vtable;Rows*rows;Functor(){}};
 union{Functor object;void*words[5];};
 __forceinline Callback(void*v,Rows*r):object(){object.rows=r;object.vtable=v;}
};
extern void*g_000000014163DE68[]; // 0x000000014163DE68
void sub_0000000140203F60(unsigned char,const char*,const char*,const char*,Field*,Size,Callback*); // 0x0000000140203F60
// iblis: differs actual32B schema and40B callback, all seven physical slots unchanged.
extern unsigned g_0000000141C81470; // 0x0000000141C81470
extern unsigned g_0000000141C81474; // 0x0000000141C81474
struct MapArray{MapRecord*data;Size size;Size capacity:63;Size notOwned:1;};
extern MapArray g_0000000141D26180; // 0x0000000141D26180
// iblis: differs full actual contiguous24B engine-array object (pointer0,count8,capacity/ownership10), canonical old pointer-only view is its first field.
struct Index{int start,end;};
alignas(16)
extern Index g_0000000141DEC7F0[36]; // 0x0000000141DEC7F0
// Native aligned stores independently prove16-byte alignment of the same36x8-byte index array.
extern const char g_000000014156F4D0[36][16]; // 0x000000014156F4D0
extern const char g_000000014156F710[20][8]; // 0x000000014156F710
// Array shapes are actual primary LvlTbls93/95; current36x16 region ends exactly at the20x8 tile-name table.
__forceinline MapRecord*End(MapArray*self){return self->data+self->size;}
__forceinline void Erase(MapArray*self,MapRecord*first,MapRecord*last){
 if(first!=last){auto end=End(self);auto count=end-last;memcpy(first,last,count*sizeof(MapRecord));self->size=(first+count)-self->data;}
}
// Actual source-known engine Reserve/Resize templates, also verified for other record sizes (268470/24C0F0); no shortcut zero-length copy.
__forceinline void Reserve(MapArray*self,Size required){
 if(required>self->capacity){
  Size capacity=(self->capacity>>1)+self->capacity;
  if(capacity<required)capacity=required;
  self->capacity=capacity;
  auto a=sub_0000000140B3AC60();
  auto data=static_cast<MapRecord*>(a->pVtbl->Alloc(a,capacity*sizeof(MapRecord),16));
  auto out=data;
  for(auto p=self->data,end=p+self->size;p!=end;++p,++out)*out=*p;
  if(!self->notOwned){void*old=self->data;auto allocator=sub_0000000140B3AC60();allocator->pVtbl->Free(allocator,old);}
  self->data=data;self->notOwned=0;
 }
}
__forceinline void Resize(MapArray*self,Size required){
 if(required<self->size)Erase(self,self->data+required,End(self));
 else if(required>self->size){Reserve(self,required);for(auto p=End(self),end=self->data+required;p!=end;++p)new(p)MapRecord();self->size=required;}
}
__forceinline int LevelType(const char*name){
 if(name[0]!='0'){
  for(int i=0;i<36;++i)if(!strcmp(name,g_000000014156F4D0[i]))return i;
  D2_ASSERT(false);
 }
 return 0;
}
__forceinline int TileType(const char*name){
 if(name[0]!='0'){
  for(int i=0;i<20;++i)if(!strcmp(name,g_000000014156F710[i]))return i;
  D2_ASSERT(false);
 }
 return 0;
}
__forceinline Rows LoadRows(unsigned char version,Field*fields){
 Rows rows;
 {Callback callback(g_000000014163DE68,&rows);sub_0000000140203F60(version,"AutoMap","AutoMap","AutoMap",fields,44,&callback);}
 return static_cast<Rows&&>(rows);
}
// 0x000000014025B450
void DATATBLS_LoadAutomapTxt(unsigned char version){
 // Actual seed poststate after primary InitSeed then InitLowSeed(0), retaining observed high-before-low publication.
 g_0000000141C81474=666;g_0000000141C81470=0;
 Field fields[]={
 {"LevelName",1,15,0,nullptr},{"TileName",1,7,16,nullptr},{"Style",4,0,24,nullptr},
 {"StartSequence",4,0,25,nullptr},{"EndSequence",4,0,26,nullptr},
 {"Cel1",2,0,28,nullptr},{"Cel2",2,0,32,nullptr},{"Cel3",2,0,36,nullptr},{"Cel4",2,0,40,nullptr},{"end",0,0,0,nullptr}
 };
 {
  Rows raw=LoadRows(version,fields);
  Size count=raw.size;
  Resize(&g_0000000141D26180,count);
  Raw*source=raw.data;
  for(Size i=0;i<count;++i){
   auto&dst=g_0000000141D26180.data[i];auto&src=source[i];
   dst.level=LevelType(src.level);dst.tile=TileType(src.tile);
   dst.style=src.style;dst.start=src.start;dst.end=src.end;
   dst.cels[0]=src.cels[0];dst.cels[1]=src.cels[1];dst.cels[2]=src.cels[2];dst.cels[3]=src.cels[3];dst.count=0;
   for(int j=0;j<4;++j){if(dst.cels[j]==-1)break;++dst.count;}
   D2_ASSERT(dst.count);
  }
 }
 // Primary final bound is a local count; current native snapshots the completed global vector after freeing raw rows.
 Size total=g_0000000141D26180.size;
 for(int i=0;i<36;++i){g_0000000141DEC7F0[i].start=-1;g_0000000141DEC7F0[i].end=-1;}
 Size counter=0;
 while(counter<total){
  int level=g_0000000141D26180.data[counter].level;
  g_0000000141DEC7F0[level].start=static_cast<int>(counter);
  while(counter+1<total&&level==g_0000000141D26180.data[counter+1].level)++counter;
  ++counter;g_0000000141DEC7F0[level].end=static_cast<int>(counter);
 }
 // The classic final counter postcondition has no current retail site; current three fatal sites are level/tile/cell validation.
 // Counter remains<=total by the loop bounds, so no new runtime check is introduced here.
}
