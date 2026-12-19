struct D2UnitStrc{int type;int classId;int id;char pC[0xCC];void* inventory;};
struct Node_14037F410{char p0[0x10];union{int value;unsigned short state;};};
unsigned short sub_000000014037E960(void*,D2UnitStrc*); // 0x000000014037E960
Node_14037F410* sub_000000014037EA50(D2UnitStrc*,D2UnitStrc*); // 0x000000014037EA50
// iblis: differs typed live unit pointers replace the older Unit_14037F410/void pointer views; same actual lookup ABI and node-state10 representation.
void sub_000000014035E6A0(void*,void*); // 0x000000014035E6A0
__forceinline void Clear(D2UnitStrc* a,D2UnitStrc* b){auto r=sub_000000014037EA50(a,b);if(a!=b&&r)r->value=0;}
__forceinline void Set(D2UnitStrc* a,D2UnitStrc* b,int value){auto r=sub_000000014037EA50(a,b);if(a!=b&&r)r->value=value;}
// Non-original partial unit/relation views; actual lookup/self guard preserved.
// 0x00000001404167D0
void sub_00000001404167D0(void* unused,D2UnitStrc* a,D2UnitStrc* b){if(a==b){sub_000000014037EA50(a,a);sub_000000014035E6A0(a,a);return;}auto r=sub_000000014037EA50(a,b);if(r)r->value=0;if(a&&a->inventory&&a->type==0&&sub_000000014037E960(a->inventory,a)!=0xFFFF){auto r=sub_000000014037EA50(b,a);if(r)r->value=1;}else {auto r=sub_000000014037EA50(b,a);if(r)r->value=0;}sub_000000014035E6A0(a,b);sub_000000014035E6A0(b,a);}


