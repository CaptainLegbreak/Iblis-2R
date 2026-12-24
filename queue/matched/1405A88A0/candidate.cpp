struct Pool_14053CE60;
void* sub_000000014066B4D0(); // 0x000000014066B4D0
struct Pool_140525150;
struct Registry_140525150
{
    Pool_140525150& Assure();   // 0x0000000140525150
};
struct Pool_1405255E0;
struct Registry_1405255E0
{
    Pool_1405255E0& Assure();   // 0x00000001405255E0
};
struct Registry_14053CA80
{
    Pool_14053CE60& Assure();   // 0x000000014053CA80
};
struct Pool_140538480;
struct Registry_140538480
{
    Pool_140538480& Assure();   // 0x0000000140538480
};
struct Registry_14053CE60
{
    Pool_14053CE60& Assure();   // 0x000000014053CE60
};
struct Range_1405A88A0{void* first;void* auxiliary;void* end;void* copyFirst;};
void sub_00000001405AF060(Range_1405A88A0*,int); // 0x00000001405AF060
void sub_00000001405AF210(Range_1405A88A0*,int); // 0x00000001405AF210
// Inferred two-range processing, preserving real getter order and iterator snapshots.
// 0x00000001405A88A0
void sub_00000001405A88A0(){auto owner=sub_000000014066B4D0();{Range_1405A88A0 range;range.first=(&((Registry_140525150*)owner)->Assure());auto first=range.first;auto end=(&((Registry_1405255E0*)owner)->Assure());range.auxiliary=(&((Registry_14053CA80*)owner)->Assure());range.end=end;range.copyFirst=first;sub_00000001405AF060(&range,0);}{Range_1405A88A0 range;range.first=(&((Registry_140538480*)owner)->Assure());auto first=range.first;auto end=(&((Registry_1405255E0*)owner)->Assure());range.auxiliary=(&((Registry_14053CE60*)owner)->Assure());range.end=end;range.copyFirst=first;sub_00000001405AF210(&range,0);}}
