#include <emmintrin.h>
#include <intrin.h>
struct D2UnitStrc;struct D2ActiveRoomStrc;struct Game4800C0;
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc*); // 0x000000014027EBF0
struct Search4800C0 {D2UnitStrc* first;int id;int pad;D2UnitStrc* second;int x,y,flag;};
struct __declspec(align(16)) RoomPair4800C0 {D2ActiveRoomStrc* first;D2ActiveRoomStrc* second;};
void sub_00000001403AE280(); // 0x00000001403AE280
void sub_00000001403ACFE0(Game4800C0*,D2UnitStrc*,RoomPair4800C0*,int,int,void(*)(),Search4800C0*,int); // 0x00000001403ACFE0
// 0x00000001404800C0
D2UnitStrc* sub_00000001404800C0(Game4800C0* game,D2UnitStrc* unit,int value){Search4800C0 search;search.first=0;search.id=-1;search.second=0;search.x=value;search.y=value;search.flag=0;if(game && unit){RoomPair4800C0 rooms={UNITS_GetRoom(unit),0};/* Non-original compiler boundary preserves the observed aligned room-pair transfer. */ auto snapshot=_mm_load_ps((float*)&rooms);_ReadWriteBarrier();_mm_store_si128((__m128i*)&rooms,_mm_castps_si128(snapshot));sub_00000001403ACFE0(game,unit,&rooms,3,0xA783,sub_00000001403AE280,&search,0);if(search.first)return search.first;return search.second;}return 0;}


