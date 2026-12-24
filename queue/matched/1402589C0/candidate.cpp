#include <cstring>
#include <algorithm>
int sub_000000014025D1E0(char*,const char*,...); // 0x000000014025D1E0
inline void CopyPath(char* dest,const char* source){auto count=std::min<size_t>(59,std::strlen(source));std::memcpy(dest,source,count);dest[count]=0;}
// 0x00000001402589C0
void sub_00000001402589C0(void*,char* path){const auto length=std::strlen(path);if(length){auto p=path;auto remaining=length;for(;remaining;--remaining,++p)if(*p=='/')*p='\\';if(length>1){char full[60];sub_000000014025D1E0(full,"%s\\%s","data\\global\\tiles",path);CopyPath(path,full);}}}



