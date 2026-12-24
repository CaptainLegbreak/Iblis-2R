struct Object_7F5B30;
struct Field_7F5B30{char pad0[8];unsigned int type:31;unsigned int array:1;unsigned int padC,offset;};
struct Fields_7F5B30{char pad0[0x30];Field_7F5B30**data;unsigned int count;void Reset(Object_7F5B30*)const;};
struct Context_7F5B30{Fields_7F5B30*fields;};
struct Metadata_7F5B30{char pad0[0x10];Context_7F5B30*context;};
struct Object_7F5B30{virtual void Slot0();virtual void Slot1();virtual void Slot2();virtual void Slot3();virtual Metadata_7F5B30*Metadata();};
struct Value_7F5B30{unsigned int value,pad;};struct Array_7F5B30{Value_7F5B30*data;unsigned int count;};
struct Objects_7F5B30{Object_7F5B30**data;unsigned int count;};
// Non-original equivalent metadata-container reset boundary.
inline void Fields_7F5B30::Reset(Object_7F5B30*object)const{unsigned int count=this->count;auto it=this->data;if(count){unsigned long long remaining=count;for(;remaining;remaining-=1,++it){auto field=*it;auto type=field->type;auto isArray=field->array;if(type==19){auto payload=(char*)object+field->offset;if((unsigned char)isArray!=0){auto array=(Array_7F5B30*)payload;for(unsigned int j=0;j<array->count;++j)array->data[j].value=0;}else*(unsigned int*)payload=0;}}}}
// Non-original inferred metadata field prefixes; only type19 payload DWORDs are reset, leaving each adjacent DWORD unchanged.
// 0x0000000140784A10
void sub_0000000140784A10(Objects_7F5B30*p){for(unsigned int i=0;i<p->count;++i){auto object=p->data[i];if(object){object->Metadata()->context->fields->Reset(object);}}}
