struct Unit{char unknown[0xC];int mode;};
Unit* sub_0000000140073B10(int); // 0x0000000140073B10
void* GetPlayerData(Unit*); // 0x000000014027D6D0
struct Owner_1402221C0;
bool sub_00000001402238F0(Owner_1402221C0*); // 0x00000001402238F0
void sub_000000014016A8E0(void*,int); // 0x000000014016A8E0
extern int g_PlayerIndex; // 0x0000000141EBE5EC
struct Owner_1402221C0{void** vtable;char unknown[0x5B8];int value;};
struct Detail_1402221C0{unsigned magic;char unknown[0x3C];void* blocker;};
// Inferred widget action gating by live player state. Protected callees retained as opaque calls only.
// 0x00000001402221C0
void sub_00000001402221C0(Owner_1402221C0* self,void* argument){if(!sub_00000001402238F0(self))return;auto action=((void*(*)(Owner_1402221C0*,void**))self->vtable[24])(self,&argument);if(!sub_0000000140073B10(g_PlayerIndex))return;auto unit=sub_0000000140073B10(g_PlayerIndex);if(!unit||unit->mode==17)return;unit=sub_0000000140073B10(g_PlayerIndex);if(unit){auto detail=(Detail_1402221C0*)GetPlayerData((Unit*)unit);if(detail&&detail->magic==0x1020304&&detail->blocker)return;}if(action)sub_000000014016A8E0(action,self->value);}
