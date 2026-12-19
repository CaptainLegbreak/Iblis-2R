struct D2UnitStrc{int type;int classId;int id;char pC[0xCC];void* inventory;};
struct Node_14037F410{char p0[0x10];union{int value;unsigned short state;};};
unsigned short sub_000000014037E960(void*,D2UnitStrc*); // 0x000000014037E960
Node_14037F410* sub_000000014037EA50(D2UnitStrc*,D2UnitStrc*); // 0x000000014037EA50
// iblis: differs typed live unit pointers replace the older Unit_14037F410/void pointer views; same actual lookup ABI and node-state10 representation.
inline int Id(D2UnitStrc* u){if(!u)return -1;return u->id;}
__forceinline unsigned short GetState(D2UnitStrc* a,D2UnitStrc* b){auto r=sub_000000014037EA50(a,b);if(a==b)return 0;if(r)return r->state;return 0;}
__forceinline void SetState(D2UnitStrc* a,D2UnitStrc* b,int value){auto r=sub_000000014037EA50(a,b);if(a!=b&&r)r->value=value;}
// Non-original minimal unit/relation prefixes; common lookup/set helpers preserve observed self guards and repeated lookup calls.
// 0x0000000140416060
void sub_0000000140416060(D2UnitStrc* a,D2UnitStrc* b){if(Id(a)==Id(b))return;if(a&&a->inventory&&a->type==0&&sub_000000014037E960(a->inventory,a)!=0xFFFF)SetState(b,a,1);else{if(GetState(b,a)==4){SetState(a,b,2);return;}SetState(b,a,0);}SetState(a,b,1);}



