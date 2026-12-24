struct sub_00000001402533C0_Obj;
void sub_00000001402533C0(sub_00000001402533C0_Obj*); // 0x00000001402533C0
struct Unit_140213940;
void sub_00000001402537A0(Unit_140213940*,void*,int,int); // 0x00000001402537A0
void sub_00000001402CFDF0(void*,Unit_140213940*); // 0x00000001402CFDF0
struct ItemData_140213940{char unknown[0x18];unsigned int flags;};
struct Unit_140213940{int type;char unknown[0xC];ItemData_140213940* data;};
inline unsigned ItemFlag_140213940(Unit_140213940* unit,unsigned mask){if(!unit||unit->type!=4)return 0;auto data=unit->data;if(!data)return 0;return data->flags&mask;}
inline void SetItemFlag_140213940(Unit_140213940* unit,unsigned mask,bool enabled){if(unit&&unit->type==4){auto data=unit->data;if(data){if(enabled)data->flags|=mask;else data->flags&=~mask;}}}
// non-original: inferred item flag accessors and stat-list reset/update view. Unproved unused formal is conservatively zeroed.
// 0x0000000140213940
void sub_0000000140213940(Unit_140213940* unit,void* context,unsigned char enabled){
 if(ItemFlag_140213940(unit,0x4000000))return;
 sub_00000001402533C0((sub_00000001402533C0_Obj*)unit);sub_00000001402537A0(unit,nullptr,0,0);
 SetItemFlag_140213940(unit,0x10000000,enabled!=0);sub_00000001402CFDF0(context,unit);
}
