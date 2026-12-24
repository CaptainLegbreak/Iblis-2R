struct Key_1400845E0{const char* data;unsigned long long size;};
unsigned long long sub_000000014005F960(const char*,unsigned long long); // 0x000000014005F960
void** sub_0000000140064A60(unsigned long long,void**,const Key_1400845E0*); // 0x0000000140064A60
struct Iterator_1400845E0{void* node;void** bucket;void** end;Iterator_1400845E0(void* n,void** b,void** e){bucket=b;end=e;node=n;}};
struct Map_1400845E0{unsigned long long capacity;void** buckets;Iterator_1400845E0 Find(const Key_1400845E0&)const;};
// Inferred SpriteCache chained-table lookup. Iterator's bucket/end use observed Win64 address arithmetic even for an absent bucket array.
// 0x00000001400845E0
Iterator_1400845E0 Map_1400845E0::Find(const Key_1400845E0& key)const{auto data=buckets;auto count=capacity;if(!data){auto end=(void**)(count*8);return {nullptr,end,end};}auto hash=sub_000000014005F960(key.data,key.size);auto mask=count-1;auto bucket=(void**)((unsigned long long)data+(hash&mask)*8);auto result=sub_0000000140064A60(mask,bucket,&key);auto end=(void**)((unsigned long long)data+count*8);void* node=*result;if(!node)return {nullptr,end,end};return {node,bucket,end};}
