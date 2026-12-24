#include <cstring>
#include <algorithm>
struct StringView_1401A9400{const char* text;unsigned long long length;};
void* sub_0000000140477D70(const StringView_1401A9400*); // 0x0000000140477D70
__forceinline unsigned long long Bounded236D50(const char* data,unsigned long long length){auto cursor=data;auto end=data+length;while(cursor<end&&*cursor)++cursor;return cursor-data;}
// Non-original minimal text-view and bounded-output representation.
// 0x00000001401F2000
void sub_00000001401F2000(const char* text,char* destination,unsigned long long capacity){if(!text)return;if(!destination)return;StringView_1401A9400 view;view.text=text;unsigned long long initialLength;if(*text)initialLength=strlen(text);else initialLength=0;view.length=initialLength;const char* source=(const char*)sub_0000000140477D70(&view);auto length=Bounded236D50(source,strlen(source));if(capacity){auto count=std::min(capacity-1,length);memcpy(destination,source,count);destination[count]=0;}}
