struct D2DrlgRoomStrc { char unk0[0x10]; D2DrlgRoomStrc** pRooms; unsigned long long nRooms; char unk20[8]; unsigned short nCounts[4]; };
typedef void (*RoomCallback_14027FFF0)(unsigned char,D2DrlgRoomStrc*);
extern RoomCallback_14027FFF0 g_000000014156F808[4]; // 0x000000014156F808
// 0x000000014027FFF0
void sub_000000014027FFF0(unsigned char nAct,D2DrlgRoomStrc* pRoom,unsigned char nType)
{
 for (unsigned long long n=0;n<pRoom->nRooms;++n) {
  D2DrlgRoomStrc* pNext=pRoom->pRooms[n];
  if (pNext) {
   --pNext->nCounts[nType];
   g_000000014156F808[nType](nAct,pNext);
   if (nType<3) sub_000000014027FFF0(nAct,pNext,nType+1);
  }
 }
}
