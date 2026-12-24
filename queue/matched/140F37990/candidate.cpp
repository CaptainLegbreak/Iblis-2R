// non-original: volatile views preserve the observed registry/key/entry/count snapshot order before the empty-key guard.
#include <cstring>
#pragma intrinsic(strlen)
struct View_140EE30B0{const char*p;volatile unsigned n;};struct Entry_140EE30B0{char pad[0x30];const char*name;};struct Registry_140EE30B0{char pad[0x1c];unsigned base;Entry_140EE30B0**volatile p;volatile unsigned n;};
extern long long g_0000000141D1FE80;   // 0x0000000141D1FE80
extern int g_0000000141C48F60; // 0x0000000141C48F60
// 0x0000000140F37990
unsigned sub_0000000140F37990(const View_140EE30B0*key){auto r=(*(Registry_140EE30B0*volatile*)&g_0000000141D1FE80);unsigned lengthKey=key->n;auto entries=r->p;unsigned count=r->n;unsigned index;if(lengthKey){for(index=0;index<count;++index){auto name=entries[index]->name;if(name){unsigned length=static_cast<unsigned>(strlen(name));if(lengthKey==length&&(!length||!memcmp(key->p,name,length)))goto found;}}}index=g_0000000141C48F60;found:return r->base+index;}
