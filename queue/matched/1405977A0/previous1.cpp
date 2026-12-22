class String_140088E90
{
public:
    void MoveFrom(String_140088E90& tOther);   // 0x0000000140088E90
    char aData[0xB8];
};

void sub_000000014091C340(void* pItem);   // 0x000000014091C340
// iblis: differs it takes the item in rcx; units that only pass it on declare it without arguments

struct ItemPtr_1405977A0
{
    void* p;

    __forceinline ItemPtr_1405977A0& operator=(ItemPtr_1405977A0&& tOther)
    {
        if (p)
            sub_000000014091C340(p);
        p = tOther.p;
        tOther.p = nullptr;
        return *this;
    }
};

#pragma pack(push, 4)
struct Key_1405977A0
{
    int nX;
    int nY;
};

struct Matrix_1405977A0
{
    float aRows[4][4];
};

struct Vector3_1405977A0
{
    float x;
    float y;
    float z;
};

struct Item_1405977A0
{
    ItemPtr_1405977A0 pItem;                // 0x000
    int n08;                                // 0x008
    Key_1405977A0 t0C;                      // 0x00C
    int n14;
    String_140088E90 tName;                 // 0x018
    Matrix_1405977A0 tTransform;            // 0x0D0
    bool b110;                              // 0x110
    char pad111[3];
    Vector3_1405977A0 t114;                 // 0x114
    Vector3_1405977A0 t120;                 // 0x120
};
#pragma pack(pop)

// Move assignment: releases the item, takes the other's, and copies the rest.
// 0x00000001405977A0
Item_1405977A0* sub_00000001405977A0(Item_1405977A0* pThis, Item_1405977A0* pOther)
{
    pThis->pItem = static_cast<ItemPtr_1405977A0&&>(pOther->pItem);
    pThis->n08 = pOther->n08;
    pThis->t0C = pOther->t0C;
    pThis->tName.MoveFrom(pOther->tName);
    pThis->tTransform = pOther->tTransform;
    pThis->b110 = pOther->b110;
    pThis->t114 = pOther->t114;
    pThis->t120 = pOther->t120;
    return pThis;
}
