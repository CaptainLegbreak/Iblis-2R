// Canonical40-byte callable storage proved by0781C0; non-original explicit inline/heap target view.
struct Storage_1400781C0;struct Tagged14005F1C0;
Storage_1400781C0* sub_00000001400781C0(Storage_1400781C0*,Storage_1400781C0*); // 0x00000001400781C0
void sub_000000014005F1C0(Tagged14005F1C0*); // 0x000000014005F1C0
struct Target;struct TargetTable{void(*Destroy)(Target*,int);};struct Target{TargetTable* table;};
struct Storage_1400781C0{unsigned long long aWords[5];Storage_1400781C0():aWords{1,0,0,0,0}{}~Storage_1400781C0(){Target* target=(Target*)this;if(aWords[0]&1){target=(Target*)(aWords[0]&~1ull);if(!target)return;}target->table->Destroy(target,0);sub_000000014005F1C0((Tagged14005F1C0*)this);}Storage_1400781C0& operator=(Storage_1400781C0& other){if(this!=&other)sub_00000001400781C0(this,&other);return *this;}};
struct Owner{char pad[0x158];Storage_1400781C0 function;};
int sub_00000001403C9D70(void*,int,void*,void*,Owner*,Storage_1400781C0*); // 0x00000001403C9D70
// 0x000000014039E230
int sub_000000014039E230(void* context,int id,void* a,void* b,Owner* owner){Storage_1400781C0 function;if(owner)function=owner->function;return sub_00000001403C9D70(context,id,a,b,owner,&function);}
