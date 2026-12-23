struct Global2FB980{char p0[0x850];int count;int p854;void* list;};
struct Holder2FB980{char p0[0x1C8];Global2FB980* global;};
struct Link2FB980{void* p0;Link2FB980* next;void* p10;void* first;void* p20;void* second;};
struct Object{char p0[0x40];Object* modeData;char p48[8];unsigned flags;int p54;void* reference;char p60[0x14];int kind;Link2FB980* links;char p80[0x10];Holder2FB980* holder;};
void sub_000000014023D040(void*,void*); // 0x000000014023D040
void sub_00000001402E65A0(Object*); // 0x00000001402E65A0
struct Room;
void sub_00000001402E98F0(Room*room);   // 0x00000001402E98F0
void sub_00000001402FB860(Object*); // 0x00000001402FB860
struct Owner;
void sub_0000000140301140(Owner* owner);   // 0x0000000140301140
// Non-original live object/global prefixes for the observed resource detachment/cleanup path.
// 0x00000001402FB980
void sub_00000001402FB980(Object* object,int deferred){auto global=object->holder->global;if(!deferred && object->reference)sub_000000014023D040(global->list,object->reference);object->reference=0;sub_00000001402E65A0(object);if(object->flags&0x100000){object->flags^=0x100000;++global->count;sub_00000001402FB860(object);switch(object->kind){case 1:if(object->modeData)sub_0000000140301140((Owner*)object->modeData);break;case 2:if(object->modeData)sub_00000001402E98F0((Room*)object);break;}for(auto p=object->links;p;p=p->next){p->second=0;p->first=0;}if(deferred)object->flags|=0x200000;}}
