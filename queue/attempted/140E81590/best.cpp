#include <string.h>
#pragma intrinsic(strcmp)
extern int g_0000000141C48F60; // 0x0000000141C48F60
struct Name_F058C0{char pad0[0x10];int flags;char pad14[0xC];union{const char*pointer;char text[16];};const char*Data()const{return flags<0?pointer:text;}bool Equals(const char*other)const;};
inline int Compare_F058C0(const char*a,const char*b){int difference;unsigned char last;do{auto first=(unsigned char)*a++;last=(unsigned char)*b++;difference=(int)first-(int)last;}while(!difference&&last);return difference;}
inline bool Name_F058C0::Equals(const char*other)const{if(other){if(Data()==other)return true;return strcmp(Data(),other)==0;}return *Data()==0;}
struct Entry_F058C0{char pad[0x50];Name_F058C0*name;};
struct Registry_F058C0{char pad[0x88];Entry_F058C0**entries;unsigned int count;};
struct Component_F058C0{char pad[0x78];Registry_F058C0*registry;};
struct Object_F058C0{char pad[0x40];Component_F058C0*component;};
// Non-original nullable small-string lookup: null name and null key both denote the empty string.
// 0x0000000140E81590
int*sub_0000000140E81590(Object_F058C0*p,int*out,const char*key){auto registry=p->component->registry;if(registry){auto count=registry->count;auto entries=registry->entries;for(unsigned int i=0;i<count;++i){auto entry=entries[i];if(entry){auto name=entry->name;bool equal=name?name->Equals(key):(!key||!*key);if(equal){*out=i;return out;}}}}*out=g_0000000141C48F60;return out;}

