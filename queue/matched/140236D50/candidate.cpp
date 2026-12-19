#include <cstring>
#include <algorithm>
struct StringView_1401EB9D0{const char* text;unsigned long long length;};
void* sub_00000001404C3C50(const StringView_1401EB9D0*); // 0x00000001404C3C50
__forceinline unsigned long long Bounded236D50(const char* data,unsigned long long length){auto cursor=data;auto end=data+length;while(cursor<end&&*cursor)++cursor;return cursor-data;}
// Non-original minimal text-view and bounded-output representation.
// 0x0000000140236D50
void sub_0000000140236D50(const char* text,char* destination,unsigned long long capacity){if(!text)return;if(!destination)return;StringView_1401EB9D0 view;view.text=text;unsigned long long initialLength;if(*text)initialLength=strlen(text);else initialLength=0;view.length=initialLength;const char* source=(const char*)sub_00000001404C3C50(&view);auto length=Bounded236D50(source,strlen(source));if(capacity){auto count=std::min(capacity-1,length);memcpy(destination,source,count);destination[count]=0;}}
