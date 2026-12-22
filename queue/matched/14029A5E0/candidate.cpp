#include "D2Assert.h"
// Complete primary ObjectsTbls22 schema/current360B rows, individuallycorroborated146fields; current removesobsoleteunicode-name postpass and13columns/addsClass linker. Same actual8frame-count shifts retained.
using Size=unsigned long long;
struct D2BinFieldStrc{const char*name;int type,length;Size offset;void*link;};
struct D2VectorStrc{void*pData;Size nSize;Size nCapacity;__forceinline D2VectorStrc():pData(nullptr),nSize(0),nCapacity(0){}};
struct Callback {
 struct Functor{void* vtable;D2VectorStrc* rows;Functor(){}};
 union{Functor object;void* words[5];};
 // Actual40B inline capacity and vector-before-vtable constructor from supported2FB1D0.
 __forceinline Callback(void*v,D2VectorStrc*r):object(){object.rows=r;object.vtable=v;}
};
extern void* g_0000000141729560[]; // 0x0000000141729560
struct IAllocator_415AEB00;
struct AllocatorVTable{void*slots[4];void(*Free)(IAllocator_415AEB00*,void*);};
struct IAllocator_415AEB00{AllocatorVTable*pVtbl;};
IAllocator_415AEB00* sub_0000000140BB4BD0(); // 0x0000000140BB4BD0
void DATATBLS_CompileTxt(unsigned char,const char*,const char*,const char*,D2BinFieldStrc*,Size,Callback*); // 0x00000001402492B0
// iblis: differs current typed32B schema/40B callback views, all seven actual CompileTxt slots.
struct Array_14029CBA0;
void sub_000000014029CBA0(Array_14029CBA0* pThis, Array_14029CBA0* pOther);   // 0x000000014029CBA0
// Partial actual360B object-record view, consumed FrameCnt array at152; completeextent proven by row compiler/move iteration.
struct Record{unsigned char prefix[152];unsigned int frameCount[8];unsigned char tail[360-184];};
static_assert(sizeof(Record)==360,"currentobjects");
struct Tables{char before[0x2C0];void*objectLink;char gap[0x1548-0x2C8];D2VectorStrc objects;};
struct D2DataTablesSlotStrc{Tables*table;void*other;};
extern D2DataTablesSlotStrc g_aDataTables[]; // 0x0000000141E14C40
// iblis: differs actual overlay/sound fields, identical16B dataset slots.
__forceinline void FreeVector(D2VectorStrc*v){if(!(v->nCapacity&0x8000000000000000)){void*memory=v->pData;auto a=sub_0000000140BB4BD0();a->pVtbl->Free(a,memory);v->pData=nullptr;}}
struct Table_00000001407D2ED0;
Table_00000001407D2ED0* sub_00000001407D2ED0();   // 0x00000001407D2ED0
// 0x000000014029A5E0
void DATATBLS_LoadObjectsTxt(unsigned char version){
 // non-original: exactly the same1..3 dataset predicate in its observed unsigned-byte range representation.
 D2_ASSERT(static_cast<unsigned char>(version-1)<=2);
 auto table=g_aDataTables[version].table;
 D2BinFieldStrc fields[]={
{ "Class",19,63,0,&table->objectLink },
{ "Name",1,63,66,nullptr },
{ "Token",1,2,130,nullptr },
{ "Selectable0",4,0,133,nullptr },
{ "Selectable1",4,0,134,nullptr },
{ "Selectable2",4,0,135,nullptr },
{ "Selectable3",4,0,136,nullptr },
{ "Selectable4",4,0,137,nullptr },
{ "Selectable5",4,0,138,nullptr },
{ "Selectable6",4,0,139,nullptr },
{ "Selectable7",4,0,140,nullptr },
{ "SizeX",2,0,144,nullptr },
{ "SizeY",2,0,148,nullptr },
{ "FrameCnt0",2,0,152,nullptr },
{ "FrameCnt1",2,0,156,nullptr },
{ "FrameCnt2",2,0,160,nullptr },
{ "FrameCnt3",2,0,164,nullptr },
{ "FrameCnt4",2,0,168,nullptr },
{ "FrameCnt5",2,0,172,nullptr },
{ "FrameCnt6",2,0,176,nullptr },
{ "FrameCnt7",2,0,180,nullptr },
{ "FrameDelta0",3,0,184,nullptr },
{ "FrameDelta1",3,0,186,nullptr },
{ "FrameDelta2",3,0,188,nullptr },
{ "FrameDelta3",3,0,190,nullptr },
{ "FrameDelta4",3,0,192,nullptr },
{ "FrameDelta5",3,0,194,nullptr },
{ "FrameDelta6",3,0,196,nullptr },
{ "FrameDelta7",3,0,198,nullptr },
{ "CycleAnim0",4,0,200,nullptr },
{ "CycleAnim1",4,0,201,nullptr },
{ "CycleAnim2",4,0,202,nullptr },
{ "CycleAnim3",4,0,203,nullptr },
{ "CycleAnim4",4,0,204,nullptr },
{ "CycleAnim5",4,0,205,nullptr },
{ "CycleAnim6",4,0,206,nullptr },
{ "CycleAnim7",4,0,207,nullptr },
{ "Lit0",4,0,208,nullptr },
{ "Lit1",4,0,209,nullptr },
{ "Lit2",4,0,210,nullptr },
{ "Lit3",4,0,211,nullptr },
{ "Lit4",4,0,212,nullptr },
{ "Lit5",4,0,213,nullptr },
{ "Lit6",4,0,214,nullptr },
{ "Lit7",4,0,215,nullptr },
{ "BlocksLight0",4,0,216,nullptr },
{ "BlocksLight1",4,0,217,nullptr },
{ "BlocksLight2",4,0,218,nullptr },
{ "BlocksLight3",4,0,219,nullptr },
{ "BlocksLight4",4,0,220,nullptr },
{ "BlocksLight5",4,0,221,nullptr },
{ "BlocksLight6",4,0,222,nullptr },
{ "BlocksLight7",4,0,223,nullptr },
{ "HasCollision0",4,0,224,nullptr },
{ "HasCollision1",4,0,225,nullptr },
{ "HasCollision2",4,0,226,nullptr },
{ "HasCollision3",4,0,227,nullptr },
{ "HasCollision4",4,0,228,nullptr },
{ "HasCollision5",4,0,229,nullptr },
{ "HasCollision6",4,0,230,nullptr },
{ "HasCollision7",4,0,231,nullptr },
{ "IsAttackable0",4,0,232,nullptr },
{ "Start0",4,0,233,nullptr },
{ "Start1",4,0,234,nullptr },
{ "Start2",4,0,235,nullptr },
{ "Start3",4,0,236,nullptr },
{ "Start4",4,0,237,nullptr },
{ "Start5",4,0,238,nullptr },
{ "Start6",4,0,239,nullptr },
{ "Start7",4,0,240,nullptr },
{ "OrderFlag0",4,0,241,nullptr },
{ "OrderFlag1",4,0,242,nullptr },
{ "OrderFlag2",4,0,243,nullptr },
{ "OrderFlag3",4,0,244,nullptr },
{ "OrderFlag4",4,0,245,nullptr },
{ "OrderFlag5",4,0,246,nullptr },
{ "OrderFlag6",4,0,247,nullptr },
{ "OrderFlag7",4,0,248,nullptr },
{ "EnvEffect",4,0,249,nullptr },
{ "IsDoor",4,0,250,nullptr },
{ "BlocksVis",4,0,251,nullptr },
{ "Orientation",4,0,252,nullptr },
{ "PreOperate",4,0,253,nullptr },
{ "Mode0",4,0,254,nullptr },
{ "Mode1",4,0,255,nullptr },
{ "Mode2",4,0,256,nullptr },
{ "Mode3",4,0,257,nullptr },
{ "Mode4",4,0,258,nullptr },
{ "Mode5",4,0,259,nullptr },
{ "Mode6",4,0,260,nullptr },
{ "Mode7",4,0,261,nullptr },
{ "Xoffset",2,0,264,nullptr },
{ "Yoffset",2,0,268,nullptr },
{ "Draw",4,0,272,nullptr },
{ "HD",4,0,273,nullptr },
{ "TR",4,0,274,nullptr },
{ "LG",4,0,275,nullptr },
{ "RA",4,0,276,nullptr },
{ "LA",4,0,277,nullptr },
{ "RH",4,0,278,nullptr },
{ "LH",4,0,279,nullptr },
{ "SH",4,0,280,nullptr },
{ "S1",4,0,281,nullptr },
{ "S2",4,0,282,nullptr },
{ "S3",4,0,283,nullptr },
{ "S4",4,0,284,nullptr },
{ "S5",4,0,285,nullptr },
{ "S6",4,0,286,nullptr },
{ "S7",4,0,287,nullptr },
{ "S8",4,0,288,nullptr },
{ "TotalPieces",4,0,289,nullptr },
{ "XSpace",4,0,290,nullptr },
{ "YSpace",4,0,291,nullptr },
{ "Red",4,0,292,nullptr },
{ "Green",4,0,293,nullptr },
{ "Blue",4,0,294,nullptr },
{ "SubClass",4,0,295,nullptr },
{ "NameOffset",2,0,296,nullptr },
{ "MonsterOK",4,0,301,nullptr },
{ "ShrineFunction",4,0,302,nullptr },
{ "Restore",4,0,305,nullptr },
{ "RestoreVirgins",4,0,306,nullptr },
{ "Parm0",2,0,308,nullptr },
{ "Parm1",2,0,312,nullptr },
{ "Parm2",2,0,316,nullptr },
{ "Parm3",2,0,320,nullptr },
{ "Parm4",2,0,324,nullptr },
{ "Lockable",4,0,303,nullptr },
{ "Gore",4,0,304,nullptr },
{ "Sync",4,0,307,nullptr },
{ "Damage",4,0,328,nullptr },
{ "CollisionSubst",4,0,329,nullptr },
{ "Left",2,0,332,nullptr },
{ "Top",2,0,336,nullptr },
{ "Width",2,0,340,nullptr },
{ "Height",2,0,344,nullptr },
{ "OperateFn",4,0,350,nullptr },
{ "PopulateFn",4,0,349,nullptr },
{ "ClientFn",4,0,351,nullptr },
{ "InitFn",4,0,348,nullptr },
{ "Overlay",4,0,352,nullptr },
{ "BlockMissile",4,0,353,nullptr },
{ "DrawUnder",4,0,354,nullptr },
{ "OpenWarp",4,0,355,nullptr },
{ "AutoMap",2,0,356,nullptr },
{ "end",0,0,0,nullptr }
 };
 table->objectLink=((void*)sub_00000001407D2ED0());
 D2VectorStrc*target;
 {
  D2VectorStrc rows;Callback callback(g_0000000141729560,&rows);
  DATATBLS_CompileTxt(version,"objects","objects","objects",fields,360,&callback);
  D2VectorStrc result;sub_000000014029CBA0((Array_14029CBA0*)&result, (Array_14029CBA0*)&rows);FreeVector(&rows);
  target=&table->objects;
  if(target!=&result){FreeVector(target);sub_000000014029CBA0((Array_14029CBA0*)target, (Array_14029CBA0*)&result);}
  if(!(result.nCapacity&0x8000000000000000)){auto a=sub_0000000140BB4BD0();a->pVtbl->Free(a,result.pData);}
 }
 // Current source range view retains actual published output vector; no obsolete Unicode translation calls remain in current target.
 for(Record*row=(Record*)target->pData,*end=row+target->nSize;row!=end;++row)for(int i=0;i<8;++i)row->frameCount[i]<<=8;
}
