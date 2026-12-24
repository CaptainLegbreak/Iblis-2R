struct Slot_140906640{unsigned long long value;Slot_140906640& operator=(const Slot_140906640& other){value=other.value;return *this;}};
struct Array_00000001408A96D0{void* pData;unsigned long long nCount;unsigned long long nCapacity:63;unsigned long long bFlag:1; Slot_140906640* Begin(){return(Slot_140906640*)pData;}Slot_140906640* End(){return Begin()+nCount;}};
void* sub_00000001408A96D0(Array_00000001408A96D0*,unsigned long long); // 0x00000001408A96D0
extern void** g_0000000141C1DCD0; // 0x0000000141C1DCD0
struct Allocator_140906640{virtual void a();virtual void b();virtual void c();virtual void d();virtual void Free(void*);};
inline void CopyRange_140906640(void** first,void** last,void** out){while(first!=last){*out++=*first++;}}
// Inferred pointer-array reserve: elementwise copy, conditional owned-buffer release, retain lower capacity.
// 0x0000000140906640
void sub_0000000140906640(Array_00000001408A96D0* self,unsigned long long count){if(count>self->nCapacity){auto data=(Slot_140906640*)sub_00000001408A96D0(self,count);auto dest=data;
auto src=self->Begin();auto end=self->End();while(src!=end){*dest=*src;++src;++dest;}if(!self->bFlag&&self->pData)((Allocator_140906640*)&g_0000000141C1DCD0)->Free(self->pData);self->pData=data;self->bFlag=0;}}
