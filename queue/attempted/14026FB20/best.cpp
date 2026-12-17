struct ItemData {char pad[0x4e];unsigned short suffix;};
struct D2UnitStrc {int dwUnitType;unsigned dwClassId;char pad8[8];ItemData* itemData;};
int sub_000000014026E6D0(D2UnitStrc*); // 0x000000014026E6D0
inline unsigned short Suffix(D2UnitStrc* u){if(u->dwUnitType==4){if(u->itemData)return u->itemData->suffix;return 0;}return 0;}
// 0x000000014026FB20
int sub_000000014026FB20(D2UnitStrc* a,D2UnitStrc* b){if(!a||!b)return 0;int first=sub_000000014026E6D0(a);int second=sub_000000014026E6D0(b);if(first==18||first==22){if(first!=second)return 0;auto sa=Suffix(a);auto sb=Suffix(b);if(sa!=sb)return 0;return 1;}return first==second;}
