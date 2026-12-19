struct Element_1406F5AA0{void* pData;long long nCount,nCapacity; Element_1406F5AA0():pData(nullptr),nCount(0),nCapacity(0){}};
void sub_00000001406F5FD0(Element_1406F5AA0*); // 0x00000001406F5FD0
void sub_00000001406F6070(Element_1406F5AA0*,const Element_1406F5AA0*); // 0x00000001406F6070
struct Item_1406F5B00{Element_1406F5AA0 data;float value;};
struct Owner_1406F5B00{char unknown[0x38];Item_1406F5B00* begin;Item_1406F5B00* end;};
// Inferred swap-back erase, preserving copied array lifetime and scalar member.
// 0x00000001406F5B00
void sub_00000001406F5B00(Owner_1406F5B00* self,unsigned long long index){
 auto last=self->end; Item_1406F5B00 temporary;
 sub_00000001406F6070(&temporary.data,&last[-1].data);temporary.value=last[-1].value;
 auto dest=self->begin+index;
 if(dest!=&temporary){sub_00000001406F5FD0(&dest->data);sub_00000001406F6070(&dest->data,&temporary.data);}
 auto tail=self->end-1;dest->value=temporary.value;
 sub_00000001406F5FD0(&tail->data);--self->end;sub_00000001406F5FD0(&temporary.data);
}
