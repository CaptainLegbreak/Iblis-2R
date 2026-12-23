struct Pool_1405AB790;
void* sub_00000001406DB100(); // 0x00000001406DB100
struct Pool_140593AE0;
struct Registry_140593AE0
{
    Pool_140593AE0& Assure();   // 0x0000000140593AE0
};
struct Pool_140593F10;
struct Registry_140593F10
{
    Pool_140593F10& Assure();   // 0x0000000140593F10
};
struct Registry_1405AB3B0
{
    Pool_1405AB790& Assure();   // 0x00000001405AB3B0
};
struct Pool_1405A6DB0;
struct Registry_1405A6DB0
{
    Pool_1405A6DB0& Assure();   // 0x00000001405A6DB0
};
struct Registry_1405AB790
{
    Pool_1405AB790& Assure();   // 0x00000001405AB790
};
struct Range_140617890{void* first;void* auxiliary;void* end;void* copyFirst;};
void sub_000000014061E9C0(Range_140617890*,int); // 0x000000014061E9C0
void sub_000000014061EB60(Range_140617890*,int); // 0x000000014061EB60
// Inferred two-range processing, preserving real getter order and iterator snapshots.
// 0x0000000140617890
void sub_0000000140617890(){auto owner=sub_00000001406DB100();{Range_140617890 range;range.first=(&((Registry_140593AE0*)owner)->Assure());auto first=range.first;auto end=(&((Registry_140593F10*)owner)->Assure());range.auxiliary=(&((Registry_1405AB3B0*)owner)->Assure());range.end=end;range.copyFirst=first;sub_000000014061E9C0(&range,0);}{Range_140617890 range;range.first=(&((Registry_1405A6DB0*)owner)->Assure());auto first=range.first;auto end=(&((Registry_140593F10*)owner)->Assure());range.auxiliary=(&((Registry_1405AB790*)owner)->Assure());range.end=end;range.copyFirst=first;sub_000000014061EB60(&range,0);}}
