#include <cstdint>
struct View{void* data;unsigned count,stride;};
struct Capture{View destination,source;void* context;void* reserved;void* extra;};
using Handler=void(*)(Capture*);
extern Handler g_00000001415EAA30[4]; // 0x00000001415EAA30
struct Callback{Capture* capture;Handler handler;};
void sub_0000000140FD11A0(void*,unsigned,Callback*); // 0x0000000140FD11A0
// non-original: selected qualified incoming stack flag read preserves the observed early shift phase; no extra storage is introduced.
// Inferred synchronous buffer-operation adapter. Eight physical argument positions follow observed fifth/seventh/eighth stack inputs; second/sixth old values unused.
// 0x0000000141045BF0
void sub_0000000141045BF0(void* self,void*,const View* destination,const View* source,void* context,void*,void* extra,volatile unsigned flags){auto shifted=flags>>2;auto low=reinterpret_cast<std::uintptr_t>(*static_cast<void* volatile const*>(&destination->data))&15;std::uint64_t aligned=static_cast<std::uint64_t>(low==0)&static_cast<std::uint64_t>(destination->stride==16);Capture capture{*destination,*source,context,nullptr,extra};auto functions=(source->data&&source->count)?g_00000001415EAA30:g_00000001415EAA30+1;Callback callback{&capture,functions[aligned*2]};sub_0000000140FD11A0(self,shifted,&callback);}




