#include <cstring>
struct String_140035890;
void sub_000000014005CDA0(String_140035890*,const char*,unsigned __int64); // 0x000000014005CDA0
int sub_0000000140D1FA90(void*); // 0x0000000140D1FA90
void sub_0000000140D1F4C0(int,char*); // 0x0000000140D1F4C0
// 0x0000000140CDA7F0
String_140035890* sub_0000000140CDA7F0(void* source,String_140035890* result){
 int id=sub_0000000140D1FA90(source);
 char buffer[256];memset(buffer,0,sizeof buffer);
 sub_0000000140D1F4C0(id,buffer);
 unsigned __int64 length=*buffer ? strlen(buffer) : 0;
 sub_000000014005CDA0(result,buffer,length);return result;
}


