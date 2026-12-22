#include <cstdint>
struct MissileData_1402D77D0
{
    char unk0x00[0x20];
    int nTargetX;                           // 0x20
    int nTargetY;                           // 0x24
 int ownerType,ownerId,sourceType,sourceId;
};

struct Unit_1402D77D0
{
    int dwUnitType;                         // 0x00
    int dwClassId;                          // 0x04
    char unk0x08[0x08];
    MissileData_1402D77D0* pMissileData;    // 0x10
    char unk0x18[0x1BD - 0x18];
    unsigned char nVersion;                 // 0x1BD
};

struct Target_1402D77D0
{
    int nX;                                 // 0x00
    char unk0x04[0x04];
    int nY;                                 // 0x08
};

void sub_00000001402D77D0(Unit_1402D77D0*,const Target_1402D77D0*); // 0x1402D77D0
struct Context{void* unused;Target_1402D77D0* target;bool active;char pad[7];Unit_1402D77D0* owner;int* pCount;};
inline MissileData_1402D77D0* GetData(Unit_1402D77D0* unit){if(unit&&unit->dwUnitType==3)return unit->pMissileData;return nullptr;}
// non-original: integer field-address views retain the observed nullable adjusted-address guards without C++ null-member arithmetic.
inline void SetField(Unit_1402D77D0* unit,uintptr_t offset,int value){bool bNotMissile = !unit||unit->dwUnitType!=3;
if(bNotMissile)return;auto data=unit->pMissileData;if(data == 0)return;auto field=reinterpret_cast<int*>(reinterpret_cast<uintptr_t>(data)+offset);if(field)*field=value;}
__forceinline int GetType(Unit_1402D77D0* unit){int result=6;if(unit)result=unit->dwUnitType;return result;}
// 0x140405E80
void sub_0000000140405E80(Context* context,Unit_1402D77D0** input){auto unit=*input;sub_00000001402D77D0(unit,context->target);if(context->active){auto owner=context->owner;auto data=GetData(unit);if(data){if(owner){data->ownerType=owner->dwUnitType;data->ownerId=*reinterpret_cast<int*>(reinterpret_cast<char*>(owner)+8);}else{data->ownerType=0;data->ownerId=-1;}}int type=GetType(context->owner);SetField(unit,0x30,type);int id=-1;if(context->owner)id=*reinterpret_cast<int*>(reinterpret_cast<char*>(context->owner)+8);SetField(unit,0x34,id);}++*context->pCount;}
