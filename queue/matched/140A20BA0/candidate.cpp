struct Entry{unsigned long long index;};
struct Arena{char prefix[0xB8];char* first;char* second;char gapC8[0x30];unsigned stride;};
struct Slice{char* data;Entry* entry;};
Entry* sub_0000000140A16F60(Arena*,unsigned long long,unsigned,void*); // 0x0000000140A16F60
// iblis: differs actual observed unsigned index in RDX and returned entry pointer, legacy void/data placeholder.
struct Pool_140A20A20;
void sub_0000000140A20E90(Pool_140A20A20* pThis);   // 0x0000000140A20E90
// 0x0000000140A20BA0
bool sub_0000000140A20BA0(Arena* self,unsigned index,Slice* first,Slice* second,void* context){auto entry=sub_0000000140A16F60(self,index,1,context);if(!entry){sub_0000000140A20E90((Pool_140A20A20*)self);entry=sub_0000000140A16F60(self,index,1,context);if(!entry)return false;}first->data=self->first+self->stride*entry->index;first->entry=entry;second->data=self->second+self->stride*entry->index;second->entry=entry;return true;}
