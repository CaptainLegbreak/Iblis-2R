// iblis: std:c++17
#include <cstring>
// Non-original bounded-copy helper model follows observed two length loops and memcpy+terminator, no library replacement bytes.
struct StringView_1401EB9D0{const char* data;unsigned long long size;};
void* sub_00000001404C3C50(const StringView_1401EB9D0*); // 0x00000001404C3C50
int sub_00000001400A3940(char*,const char*,...); // 0x00000001400A3940
unsigned long long sub_0000000140BC5F20(char* p0, unsigned long long nSize, const char* p2);   // 0x0000000140BC5F20
inline unsigned long long Length(const char* text){return strlen(text);}
inline void Copy(char* out,const char* text,unsigned long long capacity){auto length=Length(text);auto size=length<capacity-1?length:capacity-1;memcpy(out,text,size);out[size]=0;}
// 0x000000014009D100
char* sub_000000014009D100(char* text, int color){ char*& l_text = text;if(*l_text){StringView_1401EB9D0 view{"colorcode",9};char buffer[1024];Copy(buffer,(const char*)sub_00000001404C3C50(&view),1024);char number[3];char symbol=static_cast<char>(color+'0');sub_00000001400A3940(number,"%c",symbol);sub_0000000140BC5F20(buffer, 1024, number);sub_0000000140BC5F20(buffer, 1024, l_text);Copy(l_text,buffer,1024);}return l_text;}
