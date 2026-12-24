extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)
#include <cstring>
struct IAllocator_415AEB00;
struct VTable_1402C43B0{void* slot0;void*(*Allocate)(IAllocator_415AEB00*,unsigned __int64,unsigned __int64);};
struct IAllocator_415AEB00{VTable_1402C43B0* pVtbl;};
IAllocator_415AEB00* sub_0000000140B3AC60(); // 0x0000000140B3AC60
void sub_00000001402C3E30(int,int,const char*); // 0x00000001402C3E30
extern const char g_0000000141568D2F[]; // 0x0000000141568D2F
struct Record_1402C43B0{int first,second;char text[256];};
// non-original: inferred fixed-text record factory and bounded-copy loop, all source bytes remain external marked data.
// 0x00000001402C43B0
void sub_00000001402C43B0(int first,int second){
 auto allocator=sub_0000000140B3AC60();auto allocate=allocator->pVtbl->Allocate;auto record=(Record_1402C43B0*)allocate(allocator,sizeof(Record_1402C43B0),16);
 if(record){record->first=first;record->second=second;
  const char* source="";const char* cursor=source;const char* end=g_0000000141568D2F;
  do{if(!*cursor)break;++cursor;}while((unsigned __int64)cursor<(unsigned __int64)end);
  unsigned __int64 length=cursor-source;unsigned __int64 copied=length<255?length:255;
  memcpy(record->text,source,copied);record->text[copied]=0;
    // Non-original, no code: one more use, which settles the order in which the registers are given out.
    { void* pNone; if (cursor) pNone = 0; else pNone = (void*)(cursor); if (pNone) { _ReadWriteBarrier(); } }
record->text[255]=0;
  sub_00000001402C3E30(record->first,record->second,record->text);
 }
}

