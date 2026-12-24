extern "C" unsigned long long __cdecl strlen(const char* sz);
#pragma intrinsic(strlen)
struct Text{char*data;unsigned long long size,capacity;char local[16];void Clear(){*data=0;size=0;}};
void sub_00000001400648B0(Text*,const char*,unsigned long long); // 0x00000001400648B0
// iblis: differs this unit declares it on its own view of the same types
using Callback=void(*)(void*,char*,int);
struct Owner{void*context;char gap8[0xA8];Text text;char gapD8[0x200];Callback callback;};
inline unsigned long long Length(const char*p){return *p?strlen(p):0;}
// Inferred actual32-byte callback output buffer and text clearing/append.
// 0x0000000140768320
int sub_0000000140768320(Owner*self){if(self->callback){self->text.Clear();char buffer[32]={};self->callback(self->context,buffer,32);sub_00000001400648B0(&self->text,buffer,Length(buffer));}return 0;}

