typedef unsigned char uint8_t;
struct Record_1400F94C0 { char aData[0x144]; };
struct StatRecord; // Same table-record object; older callers use this opaque name.
Record_1400F94C0* sub_00000001400F94C0(uint8_t,int); // 0x00000001400F94C0
struct StatList { char pad00[0x20]; int nState; char pad24[0x44]; StatList* pNext; };
struct StatListEx { char pad00[0x1c]; int nFlags; char pad20[0xb0]; StatList* pFirst; StatList* pLast; };
struct D2UnitStrc { int nType; char pad04[0x84]; StatListEx* pStatList; char pad90[0x12d]; uint8_t nVersion; };
int GetTotal(StatList*,int,StatRecord*); // 0x0000000140250F10
inline StatList* FindState(StatListEx* ex,int state){
 for(auto p=ex->pFirst;p;p=p->pNext)if(p->nState==state)return p;
 for(auto p=ex->pLast;p;p=p->pNext)if(p->nState==state)return p;
 return nullptr;
}
inline StatList* UnitState(D2UnitStrc* p,int state){if(p->pStatList&&p->pStatList->nFlags<0)return FindState(p->pStatList,state);return nullptr;}
inline int GetUnitType(D2UnitStrc* p){if(!p)return 6;return p->nType;}
// 0x0000000140255080
int STATLIST_GetUnitAlignment(D2UnitStrc* p){
 if(!p||!p->pStatList)return 0;
 switch(GetUnitType(p)){case 0:case 1:break;default:return 2;}
 StatList* list=UnitState(p,105);
 if(list){auto rec=sub_00000001400F94C0(p->nVersion,172);if(rec)return GetTotal(list,0xac0000,reinterpret_cast<StatRecord*>(rec));}
 return 0;
}
