struct Object_14058A390
{
    ~Object_14058A390();   // 0x000000014058A390
    char pad0[0x48];
};

struct Owner_1407DAF10
{
    char pad0[0x10];                // 0x00
    Object_14058A390 aSlots[5];       // 0x10
};


// 0x00000001407DAF10
void sub_00000001407DAF10(Owner_1407DAF10* pOwner)
{
    Object_14058A390* pSlots = pOwner->aSlots;
    (&pSlots[4])->~Object_14058A390();
    (&pSlots[3])->~Object_14058A390();
    (&pSlots[2])->~Object_14058A390();
    (&pSlots[1])->~Object_14058A390();
    (&pSlots[0])->~Object_14058A390();
}
