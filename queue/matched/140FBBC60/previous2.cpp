// non-original: volatile views preserve the observed registry/key/entry/count snapshot order before the empty-key guard.
#include <cstring>
#pragma intrinsic(strlen)
struct View_140F673E0{const char*p;volatile unsigned n;};struct Entry_140F673E0{char pad[0x30];const char*name;};struct Registry_140F673E0{char pad[0x1c];unsigned base;Entry_140F673E0**volatile p;volatile unsigned n;};
extern long long g_0000000141E0F0A0;   // 0x0000000141E0F0A0
// iblis: differs this function dereferences the global as a registry pointer; the earlier long long declaration represents the same64-bit storage.
extern int g_0000000141D38140; // 0x0000000141D38140
// 0x0000000140FBBC60
unsigned sub_0000000140FBBC60(const View_140F673E0*key){auto r=(*(Registry_140F673E0*volatile*)&g_0000000141E0F0A0);unsigned lengthKey=key->n;auto entries=r->p;unsigned count=r->n;unsigned index;if(lengthKey){for(index=0;index<count;++index){auto name=entries[index]->name;if(name){unsigned length=static_cast<unsigned>(strlen(name));if(lengthKey==length&&(!length||!memcmp(key->p,name,length)))goto found;}}}index=g_0000000141D38140;found:return r->base+index;}
