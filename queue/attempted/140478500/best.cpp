struct StringView_0000000140077380{const char* pData;unsigned __int64 nSize;};
struct Node_0000000140077380{Node_0000000140077380* pNext;StringView_0000000140077380 tKey;};
Node_0000000140077380* sub_0000000140077380(void*,Node_0000000140077380*,const StringView_0000000140077380*); // 0x0000000140077380
unsigned __int64 sub_000000014005F960(const char*,unsigned __int64); // 0x000000014005F960
struct Iterator_140478500;
struct Table_140478500{unsigned __int64 count;Node_0000000140077380** buckets;Iterator_140478500 sub_0000000140478500(const StringView_0000000140077380*);};
struct Iterator_140478500{Node_0000000140077380* node;Node_0000000140077380** bucket;Node_0000000140077380** end;};
// non-original: inferred iterator and ignored table-argument adaptation. Verified086090 never reads its firstformal, so the already-live mask value is valid here without fabricating a callee.
// 0x0000000140478500
Iterator_140478500 Table_140478500::sub_0000000140478500(const StringView_0000000140077380* key){auto self=this;
 auto buckets=self->buckets;
 if(!buckets){auto end=(Node_0000000140077380**)(self->count*8);return {nullptr,end,end};}
 else{
  auto hash=sub_000000014005F960(key->pData,key->nSize);auto mask=self->count-1;
  hash&=mask;auto bucket=buckets+hash;
  auto previous=sub_0000000140077380((void*)mask,(Node_0000000140077380*)bucket,key);
  auto node=previous->pNext;auto end=self->buckets+self->count;
  if(!node)return {nullptr,end,end};
  return {node,bucket,end};
 }

}


