struct Key_140095180{const char* data;unsigned long long size;};
unsigned long long sub_0000000140064860(const char*,unsigned long long); // 0x0000000140064860
void** sub_0000000140069FB0(unsigned long long,void**,const Key_140095180*); // 0x0000000140069FB0
struct Iterator_140095180{void* node;void** bucket;void** end;Iterator_140095180(void* n,void** b,void** e){bucket=b;end=e;node=n;}};
struct Map_140095180{unsigned long long capacity;void** buckets;Iterator_140095180 Find(const Key_140095180&)const;};
// Inferred SpriteCache chained-table lookup. Iterator's bucket/end use observed Win64 address arithmetic even for an absent bucket array.
// 0x0000000140095180
Iterator_140095180 Map_140095180::Find(const Key_140095180& key)const{auto data=buckets;auto count=capacity;if(!data){auto end=(void**)(count*8);return {nullptr,end,end};}auto hash=sub_0000000140064860(key.data,key.size);auto mask=count-1;auto bucket=(void**)((unsigned long long)data+(hash&mask)*8);auto result=sub_0000000140069FB0(mask,bucket,&key);auto end=(void**)((unsigned long long)data+count*8);void* node=*result;if(!node)return {nullptr,end,end};return {node,bucket,end};}
