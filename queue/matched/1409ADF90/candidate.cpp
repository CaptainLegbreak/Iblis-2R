struct Entry{unsigned long long index;};
struct Arena{char prefix[0xB8];char* first;char* second;char gapC8[0x30];unsigned stride;};
struct Slice{char* data;Entry* entry;};
Entry* sub_00000001409A4350(Arena*,unsigned long long,unsigned,void*); // 0x00000001409A4350
// iblis: differs actual observed unsigned index in RDX and returned entry pointer, legacy void/data placeholder.
struct Pool_1409ADE10;
void sub_00000001409AE280(Pool_1409ADE10* pThis);   // 0x00000001409AE280
// 0x00000001409ADF90
bool sub_00000001409ADF90(Arena* self,unsigned index,Slice* first,Slice* second,void* context){auto entry=sub_00000001409A4350(self,index,1,context);if(!entry){sub_00000001409AE280((Pool_1409ADE10*)self);entry=sub_00000001409A4350(self,index,1,context);if(!entry)return false;}first->data=self->first+self->stride*entry->index;first->entry=entry;second->data=self->second+self->stride*entry->index;second->entry=entry;return true;}
