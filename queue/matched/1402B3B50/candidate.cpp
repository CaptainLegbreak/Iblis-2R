struct Global2FB980{char p0[0x850];int count;int p854;void* list;};
struct Holder2FB980{char p0[0x1C8];Global2FB980* global;};
struct Link2FB980{void* p0;Link2FB980* next;void* p10;void* first;void* p20;void* second;};
struct Object{char p0[0x40];Object* modeData;char p48[8];unsigned flags;int p54;void* reference;char p60[0x14];int kind;Link2FB980* links;char p80[0x10];Holder2FB980* holder;};
void sub_00000001401F7ED0(void*,void*); // 0x00000001401F7ED0
void sub_000000014029E790(Object*); // 0x000000014029E790
struct Room;
void sub_00000001402A1AE0(Room*room);   // 0x00000001402A1AE0
void sub_00000001402B3A30(Object*); // 0x00000001402B3A30
struct Owner;
void sub_00000001402B8550(Owner* owner);   // 0x00000001402B8550
// Non-original live object/global prefixes for the observed resource detachment/cleanup path.
// 0x00000001402B3B50
void sub_00000001402B3B50(Object* object,int deferred){auto global=object->holder->global;if(!deferred && object->reference)sub_00000001401F7ED0(global->list,object->reference);object->reference=0;sub_000000014029E790(object);if(object->flags&0x100000){object->flags^=0x100000;++global->count;sub_00000001402B3A30(object);switch(object->kind){case 1:if(object->modeData)sub_00000001402B8550((Owner*)object->modeData);break;case 2:if(object->modeData)sub_00000001402A1AE0((Room*)object);break;}for(auto p=object->links;p;p=p->next){p->second=0;p->first=0;}if(deferred)object->flags|=0x200000;}}
