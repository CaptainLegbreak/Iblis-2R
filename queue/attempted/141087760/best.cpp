struct Table_141087760{unsigned __int64 bucketCount;void** buckets;};
struct Iterator_141087760{void* node;void** bucket;void** end;};
unsigned __int64 sub_000000014107F7D0(Table_141087760*,const void*); // 0x000000014107F7D0
void** sub_0000000141087EA0(unsigned __int64,void**,const void*); // 0x0000000141087EA0
// non-original: inferred hash lookup returning a three-pointer iterator through hidden-result ABI view.
// 0x0000000141087760
Iterator_141087760* sub_0000000141087760(Table_141087760* self,Iterator_141087760* result,const void* key){
 auto size=self->bucketCount;auto buckets=self->buckets;
 if(!buckets){result->node=nullptr;result->bucket=buckets+size;result->end=buckets+size;}
 else{
  auto hash=sub_000000014107F7D0(self,key);
  auto mask=size-1;
  auto bucket=buckets+(hash&mask);
  auto found=sub_0000000141087EA0(mask,bucket,key);
  auto node=*found;
  if(!node)bucket=buckets+size;
  result->bucket=bucket;result->end=buckets+size;result->node=node;
 }
 return result;
}
