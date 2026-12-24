struct Element_140685E70{void* pData;long long nCount,nCapacity; Element_140685E70():pData(nullptr),nCount(0),nCapacity(0){}};
void sub_00000001406863A0(Element_140685E70*); // 0x00000001406863A0
void sub_0000000140686440(Element_140685E70*,const Element_140685E70*); // 0x0000000140686440
struct Item_140685ED0{Element_140685E70 data;float value;};
struct Owner_140685ED0{char unknown[0x38];Item_140685ED0* begin;Item_140685ED0* end;};
// Inferred swap-back erase, preserving copied array lifetime and scalar member.
// 0x0000000140685ED0
void sub_0000000140685ED0(Owner_140685ED0* self,unsigned long long index){
 auto last=self->end; Item_140685ED0 temporary;
 sub_0000000140686440(&temporary.data,&last[-1].data);temporary.value=last[-1].value;
 auto dest=self->begin+index;
 if(dest!=&temporary){sub_00000001406863A0(&dest->data);sub_0000000140686440(&dest->data,&temporary.data);}
 auto tail=self->end-1;dest->value=temporary.value;
 sub_00000001406863A0(&tail->data);--self->end;sub_00000001406863A0(&temporary.data);
}
