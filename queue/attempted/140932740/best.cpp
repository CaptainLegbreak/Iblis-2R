using Free_0000000140614050=void(*)(void*,int);
extern Free_0000000140614050 g_0000000141DE7278; // 0x0000000141DE7278
void sub_00000001407E3030(void**); // 0x00000001407E3030
struct Owner_140932D10;void sub_0000000140932D10(Owner_140932D10*); // 0x0000000140932D10
void sub_00000001407E9A20(void*); // 0x00000001407E9A20
struct Owner_140944060;void sub_0000000140944060(Owner_140944060*,int,unsigned); // 0x0000000140944060
struct Owner{Owner_140944060* data;unsigned count;char gapC[0xBC];void* buffer;char gapD0[0x90];char member[1];~Owner();};
inline void FreeMemory(void* p,int flags){auto release=g_0000000141DE7278;if(release)release(p,flags);else reinterpret_cast<Free_0000000140614050>(sub_00000001407E3030)(p,flags);}
// non-original: explicit physical Win64 free-hook adapter retains canonical fallback declaration and observed zero flags.

inline Owner::~Owner(){Owner* self=this;sub_0000000140932D10(reinterpret_cast<Owner_140932D10*>(reinterpret_cast<char*>(self)+0x40));sub_00000001407E9A20(self->member);if(self->buffer){FreeMemory(self->buffer,0);self->buffer=nullptr;}if(self->data){sub_0000000140944060(self->data,0,self->count);if(self->data){FreeMemory(self->data,0);self->data=nullptr;}}}



// 0x0000000140932740
void sub_0000000140932740(Owner* self){self->~Owner();}

