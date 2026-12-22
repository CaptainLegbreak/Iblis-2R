#include <cstring>
#include <algorithm>
unsigned long long sub_0000000140BC5F20(char* szDest, unsigned long long nSize, const char* szSource);   // 0x0000000140BC5F20
inline void CopyBound(char* out,const char* in){auto length=std::min(size_t(531),strlen(in));memcpy(out,in,length);out[length]=0;}
// 0x0000000140216800
void sub_0000000140216800(char* output,const char* prefix){if(*prefix){char previous[532]={};CopyBound(previous,output);CopyBound(output,prefix);sub_0000000140BC5F20(output, 532, previous);}}

