#include <emmintrin.h>
#include <string.h>
extern int g_0000000141D38140; // 0x0000000141D38140
// Non-original observed resource descriptor, keyed offset-list and returned16-byte view prefixes.
struct Field_9BB1A0{unsigned int count,type,unknown;};
struct Entry_9BB1A0{long long* offsets;unsigned long long unknown;unsigned int key,padding;};
struct Meta_9BB1A0{char pad0[0x28];Field_9BB1A0* fields;char pad30[8];unsigned int count,pad3C;Entry_9BB1A0* entries;char pad48[8];char* fallback;};
struct Stream_9BB1A0{char pad0[16];char* data;};
struct View_9BB1A0;struct Owner_9BB1A0{Stream_9BB1A0* stream;unsigned int pad8,count,pad10,key;Meta_9BB1A0* meta;View_9BB1A0 sub_00000001409BB1A0(unsigned int);};
struct View_9BB1A0{char* data;unsigned int count,elementSize;View_9BB1A0& operator=(const View_9BB1A0& other){auto value1 = (float*)this;
_mm_storeu_ps(value1,_mm_loadu_ps((const float*)&other));return*this;}};
// Non-original lookup boundary groups the demonstrated keyed-offset-list search.
inline long long* Find_9BB1A0(Meta_9BB1A0* meta,unsigned int key){Entry_9BB1A0* end=meta->entries+meta->count;for(auto it=meta->entries;it!=end;++it)if(it->key==key)return it->offsets;return nullptr;}
// Resolves an indexed field through the owner key, using inline data or negative-index fallback storage.
// 0x00000001409BB1A0
View_9BB1A0 Owner_9BB1A0::sub_00000001409BB1A0(unsigned int index){Owner_9BB1A0* owner=this;View_9BB1A0 result;result.data=nullptr;result.count=0;result.elementSize=0;if(index!=(unsigned int)g_0000000141D38140){Field_9BB1A0* field=meta->fields+index;
if(33==field->type){auto value2 = owner->key;
long long* offsets=Find_9BB1A0(owner->meta,value2);long long offset=offsets[index];char* data;if(offset>=0)data=owner->stream->data+offset;else data=owner->meta->fallback+(unsigned long long)(~(unsigned int)offset)*64;View_9BB1A0 view{data,owner->count,field->count};result=static_cast<const View_9BB1A0&>(view);}}return result;}



