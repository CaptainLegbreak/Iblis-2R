struct Source_1409D86D0
{
    char _pad00[0x10];
    char tData[8];                  // 0x10
};

struct Owner_1409D86D0
{
    char _pad00[0x18];
    Source_1409D86D0* pSource;      // 0x18
    char tFirst[0x48 - 0x20];       // 0x20
    char tSecond[8];                // 0x48
};

struct Arena_00000001409C7CB0;
struct Pool_00000001409C7CB0;
void sub_00000001409C7CB0(Arena_00000001409C7CB0* pArena, Pool_00000001409C7CB0* pPool);   // 0x00000001409C7CB0

// 0x00000001409D86D0
void sub_00000001409D86D0(Owner_1409D86D0* pOwner, Source_1409D86D0* pSource)
{
    pOwner->pSource = pSource;
    sub_00000001409C7CB0((Arena_00000001409C7CB0*)pOwner->tFirst, (Pool_00000001409C7CB0*)pSource->tData);
    sub_00000001409C7CB0((Arena_00000001409C7CB0*)pOwner->tSecond, (Pool_00000001409C7CB0*)pSource->tData);
}
