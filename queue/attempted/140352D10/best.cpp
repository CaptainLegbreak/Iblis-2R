// Canonical40-byte callable storage proved by0781C0; non-original explicit inline/heap target view.
struct Storage_14006E5A0;struct Tagged14005F1C0;
Storage_14006E5A0* sub_000000014006E5A0(Storage_14006E5A0*,Storage_14006E5A0*); // 0x000000014006E5A0
void sub_000000014005EF70(Tagged14005F1C0*); // 0x000000014005EF70
struct Target;struct TargetTable{void(*Destroy)(Target*,int);};struct Target{TargetTable* table;};
struct Storage_14006E5A0{unsigned long long aWords[5];Storage_14006E5A0():aWords{1,0,0,0,0}{}~Storage_14006E5A0(){Target* target=(Target*)this;if(aWords[0]&1){target=(Target*)(aWords[0]&~1ull);if(!target)return;}target->table->Destroy(target,0);sub_000000014005EF70((Tagged14005F1C0*)this);}Storage_14006E5A0& operator=(Storage_14006E5A0& other){if(this!=&other)sub_000000014006E5A0(this,&other);return *this;}};
struct Owner{char pad[0x158];Storage_14006E5A0 function;};
int sub_000000014037E0C0(void*,int,void*,void*,Owner*,Storage_14006E5A0*); // 0x000000014037E0C0
// 0x0000000140352D10
int sub_0000000140352D10(void* context,int id,void* a,void* b,Owner* owner){Storage_14006E5A0 function;if(owner)function=owner->function;return sub_000000014037E0C0(context,id,a,b,owner,&function);}
