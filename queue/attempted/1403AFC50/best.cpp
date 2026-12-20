#include "D2Assert.h"
struct D2GameStrc;
struct Unit_14027D6D0;
struct D2UnitStrc{int dwUnitType,classId;char gap8[0x1B5];unsigned char version;};
struct Inventory{unsigned signature;};
struct Grid{char gap[0x18];D2UnitStrc**slots;};
struct GridInfo;
extern GridInfo g_GridInfo; // 0x141995918
Grid*INVENTORY_GetGrid(Inventory*,int,GridInfo*); // 0x140285100
void*sub_000000014027D6D0(Unit_14027D6D0*); // 0x14027D6D0
void*sub_00000001402826C0(void*); // 0x1402826C0
int sub_0000000140273980(void*,int); // 0x140273980
int sub_0000000140254600(D2UnitStrc*,int,unsigned short); // 0x140254600
struct Record_14025BCE0{char gap0[0x12E];short primaryType;char gap130[0x12];unsigned char stackable;};
Record_14025BCE0*sub_000000014025BCE0(unsigned char,unsigned); // 0x14025BCE0
struct Record_14026DAD0{char aData[0xE8];};
Record_14026DAD0*sub_000000014026DAD0(unsigned char,int); // 0x14026DAD0
int ConsumeItemQuantity(D2GameStrc*,D2UnitStrc*,D2UnitStrc*,bool); // 0x1403AF480
// Actual fourinput ordinaryitemquantity API from completeknownparent: modern boolforwarded R9B aswellas Game/actor/item, returnsconsumedcountEAX. Opaque unchanged, no downstreamimplementation.
// Full inventorybodyloc accessor from knownCompositItem286D50/GetEquipped286B70 uses signature/grid0 and actual4/5slots; no assumednonnull inventory/grid or fabricatedsizes.
inline D2UnitStrc*Slot(Inventory*inv,int loc){if(!inv||inv->signature!=0x1020304)return nullptr;auto grid=INVENTORY_GetGrid(inv,0,&g_GridInfo);if(!grid)return nullptr;return grid->slots[loc];}
// OwnObj firstbaseline confirms FOUR residualLOCALCALLs to Stackable/Throwable; retailfullyexpands these completeprimary bodies, so forceinline them unchanged.
// Complete primaryItems stackable/throwable accessors. Actualtwo stackable recordnonnull retailassertsites retained, ordinarytable getters opaque.
__forceinline int Stackable(D2UnitStrc*u){if(u->dwUnitType==4){auto record=sub_000000014025BCE0(u->version,(unsigned)u->classId);D2_ASSERT(record);return record->stackable;}return 0;}
__forceinline int PrimaryType(D2UnitStrc*u){if(u->dwUnitType!=4)return -1;auto record=sub_000000014025BCE0(u->version,(unsigned)u->classId);if(!record)return -1;return record->primaryType;}
__forceinline int Throwable(D2UnitStrc*u){if(u->dwUnitType==4){int type=PrimaryType(u);auto row=sub_000000014026DAD0(u->version,type);if(row)return (unsigned char)row->aData[0x10];}return 0;}
// Full primarySkills ConsumeWeaponOrAmmoQuantity body. Actual thirdflag is independentlyobserved in completeexact3AF750 caller and is forwardedunchanged to fourthchildslot; role is notguessed beyond thisvalueflow. Only inventory/item/stat gameplay APIs, no protocol/loader/protection bodies.
// 0x1403AFC50
int sub_00000001403AFC50(D2GameStrc*g,D2UnitStrc*u,bool special)
// iblis: differs primaryGame/Unit typedpointer roles represent same Win64 pointerinputs as priorvoid*decl; actualEAXconsumedcount used>0 in exact3AF750, old3AF410voidview discardedthisresult. Allthreeactualinputsretained.
{if(u&&u->dwUnitType==0){auto weapon=static_cast<D2UnitStrc*>(sub_00000001402826C0(u));int noBow=1;if(sub_0000000140273980(weapon,27)||sub_0000000140273980(weapon,35))noBow=0;auto inv=static_cast<Inventory*>(sub_000000014027D6D0(reinterpret_cast<Unit_14027D6D0*>(u)));auto item=Slot(inv,4);if(item&&(!noBow||item==weapon)&&(Stackable(item)||Throwable(item)||sub_0000000140254600(item,125,0)))return ConsumeItemQuantity(g,u,item,special);item=Slot(inv,5);if(item&&(!noBow||item==weapon)&&(Stackable(item)||Throwable(item)||sub_0000000140254600(item,125,0)))return ConsumeItemQuantity(g,u,item,special);}return 0;}
