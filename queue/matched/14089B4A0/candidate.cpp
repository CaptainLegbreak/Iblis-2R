#include <atomic>
#include <cstring>
using Size=unsigned long long;
extern "C" __declspec(dllimport) void Sleep(unsigned long);
struct sub_00000001408909E0_Entry{unsigned nKey;char gap4[0x18];unsigned char mask;char gap1D[7];int offset24;char tail28[4];};
struct sub_00000001408909E0_Table{unsigned nCount;int nOffset;};
sub_00000001408909E0_Entry*sub_00000001408909E0(sub_00000001408909E0_Table*,unsigned); // 0x00000001408909E0
struct Instance_14152C930{char prefix[0x160a0];sub_00000001408909E0_Table*table;};
Instance_14152C930*sub_00000001407EA880(); // 0x00000001407EA880
struct Self_90CAC0{char prefix[0xc8];std::atomic<unsigned char>state;char gapC9[0x23];unsigned key;char gapF0[0xb8];unsigned char layer;};
struct Mapping_90CAC0{unsigned first,second,third;};
template<class T>static inline T* Relative_90CAC0(const int&offset){return reinterpret_cast<T*>(reinterpret_cast<Size>(&offset)+static_cast<__int64>(offset));}
static inline Mapping_90CAC0& MappingAt_90CAC0(const int&offset,int index){return Relative_90CAC0<Mapping_90CAC0>(offset)[index];}
static inline unsigned char Mask_90CAC0(unsigned bit){unsigned char value=1;return static_cast<unsigned char>(value<<bit);}
// non-original observed self-relative blob address views, preserving signed offsets without C++ pointer subtraction across unrelated objects. No extent beyond actual entry44B/mapping12B is inferred.
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
// non-original compiler entry boundary retains the observed preservation of this before its first actual polling load; no machine operation or extra read is introduced.
// 0x000000014089B4A0
Mapping_90CAC0*sub_000000014089B4A0(Self_90CAC0*self){
    // non-original: a lambda around the body; the original probably inlined a helper here
    return [&]() -> Mapping_90CAC0*
    {_ReadWriteBarrier();if(self->state.load(std::memory_order_acquire)<=1){do{Sleep(0);}while(self->state.load(std::memory_order_acquire)<=1);}auto table=sub_00000001407EA880()->table;auto entry=sub_00000001408909E0(table,self->key);auto end=Relative_90CAC0<sub_00000001408909E0_Entry>(table->nOffset)+table->nCount;if(entry==end)return nullptr;unsigned layer=self->layer;int ordinal=0;unsigned flags=entry->mask;for(int bit=0;bit<8u;++bit){if(flags&Mask_90CAC0(bit+1)){if(bit==layer){return &MappingAt_90CAC0(entry->offset24,ordinal);}++ordinal;}}return nullptr;    }();
}
