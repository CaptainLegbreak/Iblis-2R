#include <cstring>
#include <algorithm>
int sub_00000001402A4F30(char*,const char*,...); // 0x00000001402A4F30
inline void CopyPath(char* dest,const char* source){auto count=std::min<size_t>(59,std::strlen(source));std::memcpy(dest,source,count);dest[count]=0;}
// 0x00000001402A0710
void sub_00000001402A0710(void*,char* path){const auto length=std::strlen(path);if(length){auto p=path;auto remaining=length;for(;remaining;--remaining,++p)if(*p=='/')*p='\\';if(length>1){char full[60];sub_00000001402A4F30(full,"%s\\%s","data\\global\\tiles",path);CopyPath(path,full);}}}



