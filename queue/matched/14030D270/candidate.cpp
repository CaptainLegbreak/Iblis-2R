extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)
#include <cstring>
struct IAllocator_415AEB00;
struct VTable_14030D270{void* slot0;void*(*Allocate)(IAllocator_415AEB00*,unsigned __int64,unsigned __int64);};
struct IAllocator_415AEB00{VTable_14030D270* pVtbl;};
IAllocator_415AEB00* sub_0000000140BB4BD0(); // 0x0000000140BB4BD0
void sub_000000014030CC50(int,int,const char*); // 0x000000014030CC50
extern const char g_00000001415F6C40[]; // 0x00000001415F6C40
extern const char g_00000001415F6D3F[]; // 0x00000001415F6D3F
struct Record_14030D270{int first,second;char text[256];};
// non-original: inferred fixed-text record factory and bounded-copy loop, all source bytes remain external marked data.
// 0x000000014030D270
void sub_000000014030D270(int first,int second){
 auto allocator=sub_0000000140BB4BD0();auto allocate=allocator->pVtbl->Allocate;auto record=(Record_14030D270*)allocate(allocator,sizeof(Record_14030D270),16);
 if(record){record->first=first;record->second=second;
  const char* source=g_00000001415F6C40;const char* cursor=source;const char* end=g_00000001415F6D3F;
  do{if(!*cursor)break;++cursor;}while((unsigned __int64)cursor<(unsigned __int64)end);
  unsigned __int64 length=cursor-source;unsigned __int64 copied=length<255?length:255;
  memcpy(record->text,source,copied);record->text[copied]=0;
    // Non-original, no code: one more use, which settles the order in which the registers are given out.
    { void* pNone; if (cursor) pNone = 0; else pNone = (void*)(cursor); if (pNone) { _ReadWriteBarrier(); } }
record->text[255]=0;
  sub_000000014030CC50(record->first,record->second,record->text);
 }
}

