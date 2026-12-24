#include "D2Assert.h"
struct Unit357E70;
bool sub_00000001402D7E10(Unit357E70*,void*,Unit357E70*,void*,unsigned long long); // 0x00000001402D7E10
bool sub_00000001402D8700(Unit357E70*,void*,void*,void*,void*,unsigned long long,unsigned long long,bool); // 0x00000001402D8700
bool sub_00000001402D13C0(void*,Unit357E70*,void*,int,bool); // 0x00000001402D13C0
struct Scope357E70{int* kind;Unit357E70** unit;void* context;Unit357E70** other;void* data;void** owner;bool active;};
// Non-original captured-scope prefix; pointer dereferences and full64-bit stack constants follow observed native ABI.
// 0x000000014030CC50
void sub_000000014030CC50(Scope357E70* scope){if(scope->active){if(*scope->kind==0){auto success=sub_00000001402D7E10(*scope->unit,scope->context,*scope->other,scope->data,1);D2_ASSERT(success);}else if(*scope->kind==1){auto success=sub_00000001402D8700(*scope->unit,0,scope->context,0,scope->data,0,1,false);D2_ASSERT(success);success=sub_00000001402D13C0(*scope->owner,*scope->other,scope->data,1,false);D2_ASSERT(success);}}}

