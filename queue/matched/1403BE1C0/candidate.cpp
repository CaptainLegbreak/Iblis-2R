struct D2UnitStrc{int type;int classId;int id;char pC[0xCC];void* inventory;};
struct Node_140333B90{char p0[0x10];union{int value;unsigned short state;};};
unsigned short PartyId(void*,D2UnitStrc*); // 0x00000001403330E0
Node_140333B90* sub_00000001403331D0(D2UnitStrc*,D2UnitStrc*); // 0x00000001403331D0
// iblis: differs typed live unit pointers replace the older Unit_140333B90/void pointer views; same actual lookup ABI and node-state10 representation.
void sub_0000000140313450(void*,void*); // 0x0000000140313450
__forceinline void Clear(D2UnitStrc* a,D2UnitStrc* b){auto r=sub_00000001403331D0(a,b);if(a!=b&&r)r->value=0;}
__forceinline void Set(D2UnitStrc* a,D2UnitStrc* b,int value){auto r=sub_00000001403331D0(a,b);if(a!=b&&r)r->value=value;}
// Non-original partial unit/relation views; actual lookup/self guard preserved.
// 0x00000001403BE1C0
void sub_00000001403BE1C0(void* unused,D2UnitStrc* a,D2UnitStrc* b){if(a==b){sub_00000001403331D0(a,a);sub_0000000140313450(a,a);return;}auto r=sub_00000001403331D0(a,b);if(r)r->value=0;if(a&&a->inventory&&a->type==0&&PartyId(a->inventory,a)!=0xFFFF){auto r=sub_00000001403331D0(b,a);if(r)r->value=1;}else {auto r=sub_00000001403331D0(b,a);if(r)r->value=0;}sub_0000000140313450(a,b);sub_0000000140313450(b,a);}


