struct Child_140CACD30{void** vtable;};
struct List_140CACD30{char unknown[0x58];Child_140CACD30** data;unsigned long long count;Child_140CACD30* At(int index){if(index<0||(unsigned)index>=count)return nullptr;return data[index];}};
struct Group_140CACD30{char unknown[0xD8];List_140CACD30* list;};
struct Array_140CB0680;
void sub_0000000140CB0680(Array_140CB0680*); // 0x0000000140CB0680
struct Owner_140CACD30{char unknown[0x170];Group_140CACD30* group;char gap[0x50];char member[0x18];};
// Inferred group child reset through bounds-checked accessor, then actual owned array teardown.
// 0x0000000140CACD30
void sub_0000000140CACD30(Owner_140CACD30* self){if(self->group){for(int i=0;i<(int)self->group->list->count;++i){auto child=self->group->list->At(i);if(child){((void(*)(Child_140CACD30*,int))child->vtable[9])(child,0);((void(*)(Child_140CACD30*,int))child->vtable[10])(child,0);}}}sub_0000000140CB0680((Array_140CB0680*)self->member);}
