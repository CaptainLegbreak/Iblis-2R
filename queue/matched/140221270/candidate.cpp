#include "D2Assert.h"
// Full supported 93847 LoadCodeTxt/LoadShortTxt template, instantiated for current Items448.
// Labelled physical Win64 return entry: hidden output pointer RCX, five original user arguments, returned output in RAX.
using Size=unsigned long long;
struct D2BinFieldStrc{const char*name;int type,length;Size offset;void*link;};
struct IAllocator_415AEB00;struct AllocatorVTable{void*slots[4];void(*Free)(IAllocator_415AEB00*,void*);};struct IAllocator_415AEB00{AllocatorVTable*pVtbl;};
IAllocator_415AEB00* sub_0000000140B3AC60(); // 0x0000000140B3AC60
struct Buffer268150{void*data;Size size,capacity;__forceinline Buffer268150():data(nullptr),size(0),capacity(0){} __forceinline ~Buffer268150(){if(!(capacity&0x8000000000000000)){void*memory=data;auto a=sub_0000000140B3AC60();a->pVtbl->Free(a,memory);}}};
struct Callable268150{struct Functor{void*vtable;Buffer268150*rows;Functor(){}};union{Functor object;void*words[5];};__forceinline Callable268150(void*v,Buffer268150*r):object(){object.rows=r;object.vtable=v;}};
extern void* g_000000014163BF40[]; // 0x000000014163BF40
void DATATBLS_CompileTxt(unsigned char,const char*,const char*,const char*,D2BinFieldStrc*,Size,Callable268150*); // 0x0000000140203F60
// iblis: differs actual identical typed32B field and40B row-callback views, all7 slots retained.
void sub_0000000140222130(void*,Buffer268150*); // 0x0000000140222130
// 0x0000000140221270
void* sub_0000000140221270(void*out,unsigned char version,const char*name,D2BinFieldStrc*fields,const char*file,const char*table){
 Buffer268150 rows;Callable268150 callback(g_000000014163BF40,&rows);
 DATATBLS_CompileTxt(version,name,file,table,fields,448,&callback);
 sub_0000000140222130(out,&rows);
 return out;
}
