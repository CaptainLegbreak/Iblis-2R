#include <cstring>
extern const unsigned char g_00000001415EA3A8[]; // 0x00000001415EA3A8
extern const unsigned char g_00000001415EA990[]; // 0x00000001415EA990
struct Type_10CC2F0{unsigned int code;unsigned char Alignment()const{return (unsigned char)(code>>7);}unsigned int Size()const{return (Alignment()&1?g_00000001415EA990:g_00000001415EA3A8)[code&31];}};
struct Layout_10CC2F0{int capacity;int pad4;unsigned char storage[32];unsigned int count,pad2C,stride,flags;Type_10CC2F0*Data()const{if(capacity<0){Type_10CC2F0*p;memcpy(&p,storage,sizeof p);return p;}return reinterpret_cast<Type_10CC2F0*>(((unsigned long long)storage+3)&~3ULL);}Type_10CC2F0&operator[](unsigned int i)const{return Data()[i];}};
struct Result_10CC2F0{unsigned int offset,size;};
// Non-original inferred type-layout query. Header's signed heap bit selects pointer versus 4-byte-aligned inline storage; memcpy reads the pointer representation without type-punning the byte storage. Type bit7 selects size table/alignment, low5 bits select actual type. Arithmetic wraps in unsigned32 as observed.
// 0x0000000141048020
Result_10CC2F0*sub_0000000141048020(const Layout_10CC2F0*self,Result_10CC2F0*out,unsigned int index){out->offset=0;out->size=0;unsigned int total=0,size;if(self->flags&1){for(unsigned int i=0;i<index;++i){total+=(*self)[i].Size();if((*self)[i+1].Alignment()&1)total=(total+15)&~15u;}out->offset=total;size=self->stride;}else{auto count=self->count;for(unsigned int i=0;i<index;++i){auto bytes=(*self)[i].Size()*count;total+=(bytes+15)&~15u;}out->offset=total;size=(*self)[index].Size();}out->size=size;return out;}

