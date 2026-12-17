void sub_0000000140069E00(void*,const char*,unsigned long long); // 0x0000000140069E00
struct String{const char* data;unsigned long long size;char unknown[0xC0];String& operator=(const String& other){if(this!=&other)sub_0000000140069E00(this,other.data,other.size);return *this;}};
struct Entry{void* key;unsigned long long first,second;String text;Entry& operator=(const Entry& other){key=other.key;first=other.first;second=other.second;text=other.text;return *this;}};
struct Owner{char prefix[0x28];Entry* data;unsigned long long size;};
// 0x0000000140C1D700
bool sub_0000000140C1D700(Owner* self,void* key,Entry* result){for(unsigned index=0;index<self->size;++index){if(self->data[index].key==key){*result=self->data[index];return true;}}return false;}
