struct Unit{char unknown[0xC];int mode;};
Unit* sub_000000014006B290(int); // 0x000000014006B290
void* GetPlayerData(Unit*); // 0x0000000140236970
struct Owner_1401DE5C0;
bool sub_00000001401DFCE0(Owner_1401DE5C0*); // 0x00000001401DFCE0
void sub_000000014013C5F0(void*,int); // 0x000000014013C5F0
extern int g_PlayerIndex; // 0x0000000141DD2314
struct Owner_1401DE5C0{void** vtable;char unknown[0x5B8];int value;};
struct Detail_1401DE5C0{unsigned magic;char unknown[0x3C];void* blocker;};
// Inferred widget action gating by live player state. Protected callees retained as opaque calls only.
// 0x00000001401DE5C0
void sub_00000001401DE5C0(Owner_1401DE5C0* self,void* argument){if(!sub_00000001401DFCE0(self))return;auto action=((void*(*)(Owner_1401DE5C0*,void**))self->vtable[24])(self,&argument);if(!sub_000000014006B290(g_PlayerIndex))return;auto unit=sub_000000014006B290(g_PlayerIndex);if(!unit||unit->mode==17)return;unit=sub_000000014006B290(g_PlayerIndex);if(unit){auto detail=(Detail_1401DE5C0*)GetPlayerData((Unit*)unit);if(detail&&detail->magic==0x1020304&&detail->blocker)return;}if(action)sub_000000014013C5F0(action,self->value);}
