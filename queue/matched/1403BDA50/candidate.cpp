struct D2UnitStrc{int type;int classId;int id;char pC[0xCC];void* inventory;};
struct Node_140333B90{char p0[0x10];union{int value;unsigned short state;};};
unsigned short PartyId(void*,D2UnitStrc*); // 0x00000001403330E0
Node_140333B90* sub_00000001403331D0(D2UnitStrc*,D2UnitStrc*); // 0x00000001403331D0
// iblis: differs typed live unit pointers replace the older Unit_140333B90/void pointer views; same actual lookup ABI and node-state10 representation.
inline int Id(D2UnitStrc* u){if(!u)return -1;return u->id;}
__forceinline unsigned short GetState(D2UnitStrc* a,D2UnitStrc* b){auto r=sub_00000001403331D0(a,b);if(a==b)return 0;if(r)return r->state;return 0;}
__forceinline void SetState(D2UnitStrc* a,D2UnitStrc* b,int value){auto r=sub_00000001403331D0(a,b);if(a!=b&&r)r->value=value;}
// Non-original minimal unit/relation prefixes; common lookup/set helpers preserve observed self guards and repeated lookup calls.
// 0x00000001403BDA50
void sub_00000001403BDA50(D2UnitStrc* a,D2UnitStrc* b){if(Id(a)==Id(b))return;if(a&&a->inventory&&a->type==0&&PartyId(a->inventory,a)!=0xFFFF)SetState(b,a,1);else{if(GetState(b,a)==4){SetState(a,b,2);return;}SetState(b,a,0);}SetState(a,b,1);}



