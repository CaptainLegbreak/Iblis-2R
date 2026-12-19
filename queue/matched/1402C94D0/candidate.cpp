struct D2DrlgRoomStrc { char unk0[0x10]; D2DrlgRoomStrc** pRooms; unsigned long long nRooms; char unk20[8]; unsigned short nCounts[4]; };
typedef void (*RoomCallback_1402C94D0)(unsigned char,D2DrlgRoomStrc*);
extern RoomCallback_1402C94D0 g_000000014163D720[4]; // 0x000000014163D720
// 0x00000001402C94D0
void sub_00000001402C94D0(unsigned char nAct,D2DrlgRoomStrc* pRoom,unsigned char nType)
{
 for (unsigned long long n=0;n<pRoom->nRooms;++n) {
  D2DrlgRoomStrc* pNext=pRoom->pRooms[n];
  if (pNext) {
   --pNext->nCounts[nType];
   g_000000014163D720[nType](nAct,pNext);
   if (nType<3) sub_00000001402C94D0(nAct,pNext,nType+1);
  }
 }
}
