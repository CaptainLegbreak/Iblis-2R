struct Table_14110BB20{unsigned __int64 bucketCount;void** buckets;};
struct Iterator_14110BB20{void* node;void** bucket;void** end;};
unsigned __int64 sub_0000000141103B90(Table_14110BB20*,const void*); // 0x0000000141103B90
void** sub_000000014110C260(unsigned __int64,void**,const void*); // 0x000000014110C260
// non-original: inferred hash lookup returning a three-pointer iterator through hidden-result ABI view.
// 0x000000014110BB20
Iterator_14110BB20* sub_000000014110BB20(Table_14110BB20* self,Iterator_14110BB20* result,const void* key){
 auto size=self->bucketCount;auto buckets=self->buckets;
 if(!buckets){result->node=nullptr;result->bucket=buckets+size;result->end=buckets+size;}
 else{
  auto hash=sub_0000000141103B90(self,key);
  auto mask=size-1;
  auto bucket=buckets+(hash&mask);
  auto found=sub_000000014110C260(mask,bucket,key);
  auto node=*found;
  if(!node)bucket=buckets+size;
  result->bucket=bucket;result->end=buckets+size;result->node=node;
 }
 return result;
}
