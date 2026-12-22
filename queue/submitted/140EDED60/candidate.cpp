// iblis: std:c++17
#include <emmintrin.h>
#include <string.h>
extern int g_0000000141D38140; // 0x0000000141D38140
// Non-original observed resource descriptor, keyed offset-list and returned16-byte view prefixes.
struct View_EDED60;struct Meta_EDED60;struct Owner_EDED60;struct Field_EDED60{unsigned int count,type,unknown;View_EDED60 Make(Meta_EDED60*,Owner_EDED60*,unsigned int)const;};
struct Entry_EDED60{long long* offsets;unsigned long long unknown;unsigned int key,padding;};
struct Meta_EDED60{char pad0[0x28];Field_EDED60* fields;char pad30[8];unsigned int count,pad3C;Entry_EDED60* entries;char pad48[8];char* fallback;};
struct Stream_EDED60{char pad0[16];char* data;};
struct View_EDED60;struct Owner_EDED60{Stream_EDED60* stream;unsigned int pad8,count,pad10,key;Meta_EDED60* meta;View_EDED60 sub_0000000140EDED60(unsigned int);};
struct View_EDED60{char* data;unsigned int count,elementSize;View_EDED60& operator=(const View_EDED60& other){_mm_storeu_ps((float*)this,_mm_loadu_ps((const float*)&other));return*this;}};
// Non-original lookup boundary groups the demonstrated keyed-offset-list search.
inline long long* Find_EDED60(Meta_EDED60* meta,unsigned int key){Entry_EDED60* end=meta->entries+meta->count;for(auto it=meta->entries;it!=end;++it)if(it->key==key)return it->offsets;return nullptr;}
// Non-original equivalent field-view construction boundary preserves descriptor ownership of element size.
inline View_EDED60 Field_EDED60::Make(Meta_EDED60*meta,Owner_EDED60*owner,unsigned int index)const{unsigned int key=owner->key;long long* offsets=Find_EDED60(meta,key);long long offset=offsets[index];char* data;if(offset>=0)data=owner->stream->data+offset;else data=meta->fallback+(unsigned long long)(~(unsigned int)offset)*64;return View_EDED60{data,owner->count,count};}
// Resolves an indexed field through the owner key, using inline data or negative-index fallback storage.
// 0x0000000140EDED60
View_EDED60 Owner_EDED60::sub_0000000140EDED60(unsigned int index){Owner_EDED60* owner=this;View_EDED60 result;result.data=nullptr;result.count=0;memset(&result.elementSize, 0, sizeof(result.elementSize));if(index!=(unsigned int)g_0000000141D38140){Meta_EDED60* meta=owner->meta;Field_EDED60* field=meta->fields+index;if(field->type==31){View_EDED60 view=field->Make(meta,owner,index);result=static_cast<const View_EDED60&>(view);}}return result;}



