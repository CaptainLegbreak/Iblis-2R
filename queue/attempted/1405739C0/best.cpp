struct Unit{unsigned type,id;char gap8[4];int mode;char gap10[0x30];void* sequence;char gap48[0x10];int sequenceMode;};
void sub_0000000140293F90(Unit*,unsigned*,unsigned*,int*); // 0x0000000140293F90
struct Context_1405739C0{char unknown[0xAC];int first,second;};
struct Handle_1405739C0{Context_1405739C0* context;};
void sub_0000000140708590(Context_1405739C0*,int,int*); // 0x0000000140708590
inline int Mode_1405739C0(Unit* unit){if(!unit)return 0;if(unit->type<=1&&unit->sequence)return unit->sequenceMode;return unit->mode;}
// non-original: seven physical argument slots are grounded by the observed seventh-input read and reuse of fourth/fifth/sixth input homes as helper outputs.
// Inferred unit action-state forwarding: canonical update helper receives action/id/mode homes before final field publication.
// 0x00000001405739C0
void sub_00000001405739C0(void*,Unit* unit,Handle_1405739C0* handle,unsigned action,int mode,unsigned updatedAction,int value){if(action==3||action==5)return;auto context=handle->context;sub_0000000140708590(context,value,&context->first);updatedAction=action;unsigned id; if(!unit){id=0xffffffffu;mode=0;}else{id=unit->id;mode=Mode_1405739C0(unit);}sub_0000000140293F90(unit,&updatedAction,&id,&mode);context=handle->context;sub_0000000140708590(context,mode,&context->second);}

