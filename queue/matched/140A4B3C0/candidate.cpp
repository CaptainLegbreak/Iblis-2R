struct Source_140A4B3C0
{
    char _pad00[0x10];
    char tData[8];                  // 0x10
};

struct Owner_140A4B3C0
{
    char _pad00[0x18];
    Source_140A4B3C0* pSource;      // 0x18
    char tFirst[0x48 - 0x20];       // 0x20
    char tSecond[8];                // 0x48
};

struct Arena_0000000140A3A9A0;
struct Pool_0000000140A3A9A0;
void sub_0000000140A3A9A0(Arena_0000000140A3A9A0* pArena, Pool_0000000140A3A9A0* pPool);   // 0x0000000140A3A9A0

// 0x0000000140A4B3C0
void sub_0000000140A4B3C0(Owner_140A4B3C0* pOwner, Source_140A4B3C0* pSource)
{
    pOwner->pSource = pSource;
    sub_0000000140A3A9A0((Arena_0000000140A3A9A0*)pOwner->tFirst, (Pool_0000000140A3A9A0*)pSource->tData);
    sub_0000000140A3A9A0((Arena_0000000140A3A9A0*)pOwner->tSecond, (Pool_0000000140A3A9A0*)pSource->tData);
}
