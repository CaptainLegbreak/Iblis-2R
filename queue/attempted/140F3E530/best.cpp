#include <cstring>
struct Span{unsigned*data;unsigned count,stride;Span():data(nullptr),count(0),stride(0){}Span(unsigned*p,unsigned n,unsigned s):data(p),count(n),stride(s){}Span(const Span&other){memcpy(this,&other,16);}};struct Variant{Span span;unsigned type;unsigned reserved;Variant(unsigned*p,unsigned n,unsigned s):span{p,n,s?s:8},type(32){}Variant(const Variant&other){memcpy(this,&other,24);}Span Extract()const{if(type==32)return static_cast<const Span&>(span);return Span{};}};
struct Target{virtual void Slot0();virtual bool Set(Span*);};struct Service{virtual void Slot0();virtual Target*Get();};struct Owner{unsigned*data;unsigned count,stride;};
void sub_0000000140794420(unsigned*,unsigned,unsigned); // 0x0000000140794420
extern unsigned g_0000000141735940; // 0x0000000141735940
// Inferred tagged span32 dispatch with full24-byte variant representation; unknown reserved word remains unread as scalar.
// 0x0000000140F3E530
void sub_0000000140F3E530(Owner*self,Service*service){auto data=self->data;auto count=self->count;Variant argument(data,count,self->stride);auto target=service->Get();if(target){Variant copy(argument);copy.span.count=count;Span value=copy.Extract();if(target->Set(&value))return;}sub_0000000140794420(data,g_0000000141735940,count);}




