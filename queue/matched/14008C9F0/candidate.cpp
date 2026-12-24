// iblis: std:c++17
#include <cstring>
// Non-original bounded-copy helper model follows observed two length loops and memcpy+terminator, no library replacement bytes.
struct StringView_1401A9400{const char* data;unsigned long long size;};
void* sub_0000000140477D70(const StringView_1401A9400*); // 0x0000000140477D70
int sub_0000000140093040(char*,const char*,...); // 0x0000000140093040
unsigned long long sub_0000000140B4BB80(char* p0, unsigned long long nSize, const char* p2);   // 0x0000000140B4BB80
inline unsigned long long Length(const char* text){return strlen(text);}
inline void Copy(char* out,const char* text,unsigned long long capacity){auto length=Length(text);auto size=length<capacity-1?length:capacity-1;memcpy(out,text,size);out[size]=0;}
// 0x000000014008C9F0
char* sub_000000014008C9F0(char* text, int color){ char*& l_text = text;if(*l_text){StringView_1401A9400 view{"colorcode",9};char buffer[1024];Copy(buffer,(const char*)sub_0000000140477D70(&view),1024);char number[3];char symbol=static_cast<char>(color+'0');sub_0000000140093040(number,"%c",symbol);sub_0000000140B4BB80(buffer, 1024, number);sub_0000000140B4BB80(buffer, 1024, l_text);Copy(l_text,buffer,1024);}return l_text;}
