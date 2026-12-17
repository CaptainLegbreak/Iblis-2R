struct UnknownNode_1411762A0{void* p0;void* pData;};
struct UnknownRef_1411762A0{UnknownNode_1411762A0* pNode;void Forward(void*); // 0x0000000140A6CB10
};
void sub_0000000140A6BA30(void*,int); // 0x0000000140A6BA30
struct Message_141277840{void* vtable;mutable UnknownRef_1411762A0 unknown;char gap10[8];int* values;int count;int unknown24;int packedSize;int Get(int i)const{return values[i];}void sub_0000000141277840(void*)const;};
// non-original: inferred repeated packed-varint field1 serializer; independent index/byte offset match observed loop model.
// 0x0000000141277840
void Message_141277840::sub_0000000141277840(void* output)const{auto self=this;
 if(self->count>0){sub_0000000140A6BA30(output,10);sub_0000000140A6BA30(output,self->packedSize);}
 for(int i=0;i<self->count;++i)sub_0000000140A6BA30(output,self->Get(i));
 if(self->unknown.pNode&&self->unknown.pNode->pData)self->unknown.Forward(output);
}



