#define D2_NOINLINE __declspec(noinline)
#include "D2Assert.h"
struct Level_1402C9080 { char unk[0x110]; unsigned char nFlags110; };
struct D2DrlgLevelStrc { char _unk0x00[0x1C8]; Level_1402C9080* pLevel1C8; };
struct D2DrlgRoomStrc {
 char unk[0x28]; unsigned short nCounts[4]; char unk30[8]; D2DrlgRoomStrc* pPrev; char unk40[0x30]; unsigned char nType; char unk71[0x1F]; D2DrlgLevelStrc* pLevel; char unk98[0x118]; D2DrlgRoomStrc* pNext;
};
// non-original: static noinline copy of the real submitted callee exposes LTCG register-clobber knowledge while retaining its call.
// 0x00000001402C8FD0
static D2_NOINLINE void sub_00000001402C8FD0(void* pValue, unsigned char nType)
// iblis: differs the type is read as a byte (movzx dl), where the declarations pass an int
{
    D2DrlgRoomStrc* pRoom = (D2DrlgRoomStrc*)pValue;
    if (pRoom->nType == nType)
        return;

    if (pRoom->pNext && pRoom->pPrev)
    {
        pRoom->pNext->pPrev = pRoom->pPrev;
        pRoom->pPrev->pNext = pRoom->pNext;
        pRoom->pNext = 0;
        pRoom->pPrev = 0;
    }

    if (nType < 4)
    {
        D2DrlgRoomStrc* pHead = (D2DrlgRoomStrc*)((char*)pRoom->pLevel->pLevel1C8 + ((unsigned long long)nType * 0x1C0 + 0x130));
        pRoom->pPrev = pHead;
        pRoom->pNext = pHead->pNext;
        pHead->pNext->pPrev = pRoom;
        pHead->pNext = pRoom;
        pRoom->nType = nType;
    }
}

// iblis: differs the submitted callee definition reads a byte type; matching r10b next-type source.
struct Object;
void sub_00000001402FB980(Object* object,int deferred);   // 0x00000001402FB980
// 0x00000001402C9430
void sub_00000001402C9430(void*, D2DrlgRoomStrc* pRoom)
{
 unsigned char nType = pRoom->nType;
 if (nType == 4 || (nType < 4 && pRoom->nCounts[nType])) return;
 unsigned char nNewType = 0;
 do { if (pRoom->nCounts[nNewType]) break; ++nNewType; } while (nNewType < 4);
 sub_00000001402C8FD0(pRoom, nNewType);
 pRoom->nType = nNewType;
 if (nNewType == 4) {
  Level_1402C9080* pLevel = pRoom->pLevel->pLevel1C8;
  D2_ASSERT(pLevel);
  if (pLevel->nFlags110 & 1) sub_00000001402FB980((Object*)pRoom, 0);
 }
}




