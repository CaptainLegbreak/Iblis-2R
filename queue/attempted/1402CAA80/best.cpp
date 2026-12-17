#include <cstring>
struct Buffer {unsigned char* data;};
extern int g_dwBitMasks[]; // 0x000000014165ABB0
extern int g_dwInvBitMasks[]; // 0x000000014165AC60
inline void Clear(Buffer* b,long long bit){b->data[bit>>3]&=g_dwInvBitMasks[bit&7];}
inline bool Test(Buffer* b,long long bit){return (b->data[bit>>3]&g_dwBitMasks[bit&7])!=0;}
inline void Set(Buffer* b,long long bit){b->data[bit>>3]|=g_dwBitMasks[bit&7];}
// 0x00000001402CAA80
void sub_00000001402CAA80(Buffer* self,const void* source,void*,int normalize){std::memcpy(self->data,source,96);if(normalize){for(long long bit=14;bit<686;bit+=16){Clear(self,bit-1);Clear(self,bit);if(Test(self,bit-13))Set(self,bit+1);}}}

