// iblis: std:c++17
#include <cstring>
// Non-original bounded-copy helper model follows observed two length loops and memcpy+terminator, no library replacement bytes.
struct StringView_1401EB9D0{const char* data;unsigned long long size;};
void* sub_00000001404C3C50(const StringView_1401EB9D0*); // 0x00000001404C3C50
int sub_00000001400A3940(char*,const char*,...); // 0x00000001400A3940
void sub_0000000140BC5F20(char*,unsigned,const char*); // 0x0000000140BC5F20
inline unsigned long long Length(const char* text){return strlen(text);}
inline void Copy(char* out,const char* text,unsigned long long capacity){auto length=Length(text);auto size=length<capacity-1?length:capacity-1;memcpy(out,text,size);out[size]=0;}
// 0x00000001402168F0
char* sub_00000001402168F0(char* text){if(*text){StringView_1401EB9D0 view{"colorcode",9};char buffer[532];Copy(buffer,(const char*)sub_00000001404C3C50(&view),532);char number[3];sub_00000001400A3940(number,"%c",50);sub_0000000140BC5F20(buffer,532,number);sub_0000000140BC5F20(buffer,532,text);Copy(text,buffer,532);}return text;}
