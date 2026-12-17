#include <emmintrin.h>
#pragma pack(push,4)
struct Entry_141035880{char pad[0x10c];void*value;char tail[0x1f8-0x114];};
#pragma pack(pop)
// non-original: inferred aligned array view/copy interface and const-reference return expression preserve the observed scalar-build/SIMD-copy snapshot; scalar count output retains its observed register value across the copy.
struct Slice_141035880{union{struct{Entry_141035880*p;unsigned n;};__m128i bits;};Slice_141035880(Entry_141035880*v,unsigned count):p(v),n(count){}Slice_141035880(const Slice_141035880&r){bits=r.bits;}};struct Context_141035880{char pad[0x2b0];Slice_141035880 slice;};struct Handle_141035880{void*pad;Context_141035880*p;};struct Output_141035880{void**p;unsigned n;};struct Input_141035880{const char*p;unsigned pad;unsigned stride;};
extern void* g_0000000141D38330; // 0x0000000141D38330
inline Slice_141035880 GetSlice_141035880(const Handle_141035880*h,unsigned&count){if(h&&h->p){count=h->p->slice.n;Slice_141035880 value(h->p->slice.p,count);return static_cast<const Slice_141035880&>(value);}return Slice_141035880(nullptr,0);}
// 0x0000000141035880
void sub_0000000141035880(Output_141035880*out,const Input_141035880*input,const Handle_141035880*h){unsigned count=0;Slice_141035880 table=GetSlice_141035880(h,count);auto src=input->p;auto end=out->p+out->n;for(auto dst=out->p;dst<end;++dst){unsigned i=*reinterpret_cast<const unsigned*>(src);auto p=i<count?&table.p[i].value:&g_0000000141D38330;*dst=*p;src+=input->stride;}}
