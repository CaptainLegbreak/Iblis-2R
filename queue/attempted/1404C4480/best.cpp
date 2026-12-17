struct StringView_0000000140086090{const char* pData;unsigned __int64 nSize;};
struct Node_0000000140086090{Node_0000000140086090* pNext;StringView_0000000140086090 tKey;};
Node_0000000140086090* sub_0000000140086090(void*,Node_0000000140086090*,const StringView_0000000140086090*); // 0x0000000140086090
unsigned __int64 sub_0000000140064860(const char*,unsigned __int64); // 0x0000000140064860
struct Iterator_1404C4480;
struct Table_1404C4480{unsigned __int64 count;Node_0000000140086090** buckets;Iterator_1404C4480 sub_00000001404C4480(const StringView_0000000140086090*);};
struct Iterator_1404C4480{Node_0000000140086090* node;Node_0000000140086090** bucket;Node_0000000140086090** end;};
// non-original: inferred iterator and ignored table-argument adaptation. Verified086090 never reads its firstformal, so the already-live mask value is valid here without fabricating a callee.
// 0x00000001404C4480
Iterator_1404C4480 Table_1404C4480::sub_00000001404C4480(const StringView_0000000140086090* key){auto self=this;
 auto buckets=self->buckets;
 if(!buckets){auto end=(Node_0000000140086090**)(self->count*8);return {nullptr,end,end};}
 else{
  auto hash=sub_0000000140064860(key->pData,key->nSize);auto mask=self->count-1;
  hash&=mask;auto bucket=buckets+hash;
  auto previous=sub_0000000140086090((void*)mask,(Node_0000000140086090*)bucket,key);
  auto node=previous->pNext;auto end=self->buckets+self->count;
  if(!node)return {nullptr,end,end};
  return {node,bucket,end};
 }

}


