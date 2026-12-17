struct Text{char*data;unsigned long long size,capacity;char local[16];void Clear(){*data=0;size=0;}};
void sub_0000000140069E00(Text*,const char*,unsigned long long); // 0x0000000140069E00
using Callback=void(*)(void*,char*,int);
struct Owner{void*context;char gap8[0xA8];Text text;char gapD8[0x200];Callback callback;};
inline unsigned long long Length(const char*p){if(*p){unsigned long long n=~0ull;do{++n;}while(p[n]);return n;}return 0;}
// Inferred actual32-byte callback output buffer and text clearing/append.
// 0x00000001407D9440
int sub_00000001407D9440(Owner*self){if(self->callback){self->text.Clear();char buffer[32]={};self->callback(self->context,buffer,32);sub_0000000140069E00(&self->text,buffer,Length(buffer));}return 0;}

