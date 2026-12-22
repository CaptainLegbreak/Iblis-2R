struct Slot_140979010{unsigned long long value;Slot_140979010& operator=(const Slot_140979010& other){value=other.value;return *this;}};
struct Array_000000014091ACE0{void* pData;unsigned long long nCount;unsigned long long nCapacity:63;unsigned long long bFlag:1; Slot_140979010* Begin(){return(Slot_140979010*)pData;}Slot_140979010* End(){return Begin()+nCount;}};
void* sub_000000014091ACE0(Array_000000014091ACE0*,unsigned long long); // 0x000000014091ACE0
extern void** g_0000000141D0CEA0; // 0x0000000141D0CEA0
struct Allocator_140979010{virtual void a();virtual void b();virtual void c();virtual void d();virtual void Free(void*);};
inline void CopyRange_140979010(void** first,void** last,void** out){while(first!=last){*out++=*first++;}}
// Inferred pointer-array reserve: elementwise copy, conditional owned-buffer release, retain lower capacity.
// 0x0000000140979010
void sub_0000000140979010(Array_000000014091ACE0* self,unsigned long long count){if(count>self->nCapacity){auto data=(Slot_140979010*)sub_000000014091ACE0(self,count);auto dest=data;
auto src=self->Begin();auto end=self->End();while(src!=end){*dest=*src;++src;++dest;}if(!self->bFlag&&self->pData)((Allocator_140979010*)&g_0000000141D0CEA0)->Free(self->pData);self->pData=data;self->bFlag=0;}}
