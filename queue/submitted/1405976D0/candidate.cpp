#include <atomic>
#include <new>
class String_140088E90
{
public:
    void MoveFrom(String_140088E90& tOther);   // 0x0000000140088E90
    char aData[0xB8];
};

struct Shared_1405976D0
{
    char pad00[0xC4];
    std::atomic<int> nRefs;                 // 0xC4
};
struct ItemPtr_1405976D0
{
    Shared_1405976D0* p;

    ItemPtr_1405976D0(const ItemPtr_1405976D0& t) : p(t.p)
    {
        if (p)
            p->nRefs.fetch_add(1);
    }
};

struct Name_1405976D0
{
    char aData[0xB8];
    Name_1405976D0(const Name_1405976D0& tOther);   // 0x0000000140111C30
};

#pragma pack(push, 4)
struct Key_1405976D0
{
    int nX;
    int nY;
};

struct Matrix_1405976D0
{
    float aRows[4][4];
};

struct Vector3_1405976D0
{
    float x;
    float y;
    float z;
};

struct Item_1405976D0
{
    ItemPtr_1405976D0 pItem;                // 0x000
    int n08;                                // 0x008
    Key_1405976D0 t0C;                      // 0x00C
    int n14;
    Name_1405976D0 tName;                 // 0x018
    Matrix_1405976D0 tTransform;            // 0x0D0
    bool b110;                              // 0x110
    char pad111[3];
    Vector3_1405976D0 t114;                 // 0x114
    Vector3_1405976D0 t120;                 // 0x120

    Item_1405976D0(const Item_1405976D0& tOther) : pItem(tOther.pItem), n08(tOther.n08), t0C(tOther.t0C), tName(tOther.tName), tTransform(tOther.tTransform), b110(tOther.b110), t114(tOther.t114), t120(tOther.t120) {}
};
#pragma pack(pop)

// Copy construction: takes a reference to the item and copies the rest.
// 0x00000001405976D0
Item_1405976D0* sub_00000001405976D0(Item_1405976D0* pThis, const Item_1405976D0* pOther)
{
    return new (pThis) Item_1405976D0(*pOther);
}
