#include <cstring>
struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0*,const char*,unsigned __int64); // 0x000000014005CDB0
int sub_0000000140C9CE50(void*); // 0x0000000140C9CE50
void sub_0000000140C9C8B0(int,char*); // 0x0000000140C9C8B0
// 0x0000000140C5C1A0
String_1400357E0* sub_0000000140C5C1A0(void* source,String_1400357E0* result){
 int id=sub_0000000140C9CE50(source);
 char buffer[256];memset(buffer,0,sizeof buffer);
 sub_0000000140C9C8B0(id,buffer);
 unsigned __int64 length=*buffer ? strlen(buffer) : 0;
 sub_000000014005CDB0(result,buffer,length);return result;
}


