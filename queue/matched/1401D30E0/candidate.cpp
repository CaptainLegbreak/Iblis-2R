#include <cstring>
#include <algorithm>
unsigned long long sub_0000000140B4BB80(char* szDest, unsigned long long nSize, const char* szSource);   // 0x0000000140B4BB80
inline void CopyBound(char* out,const char* in){auto length=std::min(size_t(531),strlen(in));memcpy(out,in,length);out[length]=0;}
// 0x00000001401D30E0
void sub_00000001401D30E0(char* output,const char* prefix){if(*prefix){char previous[532]={};CopyBound(previous,output);CopyBound(output,prefix);sub_0000000140B4BB80(output, 532, previous);}}

