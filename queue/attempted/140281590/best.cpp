#include <cstring>
struct Buffer {unsigned char* data;};
extern int g_dwBitMasks[]; // 0x0000000141578EC0
extern int g_dwInvBitMasks[]; // 0x0000000141578E10
inline void Clear(Buffer* b,long long bit){b->data[bit>>3]&=g_dwInvBitMasks[bit&7];}
inline bool Test(Buffer* b,long long bit){return (b->data[bit>>3]&g_dwBitMasks[bit&7])!=0;}
inline void Set(Buffer* b,long long bit){b->data[bit>>3]|=g_dwBitMasks[bit&7];}
// 0x0000000140281590
void sub_0000000140281590(Buffer* self,const void* source,void*,int normalize){std::memcpy(self->data,source,96);if(normalize){for(long long bit=14;bit<686;bit+=16){Clear(self,bit-1);Clear(self,bit);if(Test(self,bit-13))Set(self,bit+1);}}}

