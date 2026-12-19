struct Child_140D2FB90{void** vtable;};
struct List_140D2FB90{char unknown[0x58];Child_140D2FB90** data;unsigned long long count;Child_140D2FB90* At(int index){if(index<0||(unsigned)index>=count)return nullptr;return data[index];}};
struct Group_140D2FB90{char unknown[0xD8];List_140D2FB90* list;};
struct Array_140D334E0;
void sub_0000000140D334E0(Array_140D334E0*); // 0x0000000140D334E0
struct Owner_140D2FB90{char unknown[0x170];Group_140D2FB90* group;char gap[0x50];char member[0x18];};
// Inferred group child reset through bounds-checked accessor, then actual owned array teardown.
// 0x0000000140D2FB90
void sub_0000000140D2FB90(Owner_140D2FB90* self){if(self->group){for(int i=0;i<(int)self->group->list->count;++i){auto child=self->group->list->At(i);if(child){((void(*)(Child_140D2FB90*,int))child->vtable[9])(child,0);((void(*)(Child_140D2FB90*,int))child->vtable[10])(child,0);}}}sub_0000000140D334E0((Array_140D334E0*)self->member);}
