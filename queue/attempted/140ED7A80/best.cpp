struct Array_140775090{void* pData;unsigned int nSize,nCapacity;};
bool sub_0000000140775090(Array_140775090*,unsigned int); // 0x0000000140775090
struct Owner_140ED7A80{char unknown[0x60];void** source;unsigned int sourceCount;char gap[0x98-0x6C];Array_140775090 output;};
inline void CopyPointers_140ED7A80(Owner_140ED7A80* self,Array_140775090* array,unsigned int count){
 if(count){unsigned __int64 offset=0,remaining=count;do{offset+=8;*(void**)((char*)array->pData+offset-8)=*(void**)((char*)self->source+offset-8);--remaining;}while(remaining);}
}
// non-original: inferred array-resize and pointer assignment shape from observed buffer accesses.
// 0x0000000140ED7A80
void sub_0000000140ED7A80(Owner_140ED7A80* self){
 unsigned int count=self->sourceCount;self->output.nSize=0;
 if(!count)return;
 auto array=&self->output;
 if(count>array->nSize){unsigned int capacity=array->nCapacity;
 if(!capacity){if(!sub_0000000140775090(array,count))return;}
 else if(count>capacity){unsigned int next=count+8+(count>>1);if(next<count||!sub_0000000140775090(array,next))return;}}
 array->nSize=count;
 CopyPointers_140ED7A80(self,array,count);
}
