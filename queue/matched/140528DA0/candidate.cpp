#include <atomic>
#include <new>
class String_14007A040
{
public:
    void MoveFrom(String_14007A040& tOther);   // 0x000000014007A040
    char aData[0xB8];
};

struct Shared_140528DA0
{
    char pad00[0xC4];
    std::atomic<int> nRefs;                 // 0xC4
};
struct ItemPtr_140528DA0
{
    Shared_140528DA0* p;

    ItemPtr_140528DA0(const ItemPtr_140528DA0& t) : p(t.p)
    {
        if (p)
            p->nRefs.fetch_add(1);
    }
};

struct Name_140528DA0
{
    char aData[0xB8];
    Name_140528DA0(const Name_140528DA0& tOther);   // 0x00000001400F2880
};

#pragma pack(push, 4)
struct Key_140528DA0
{
    int nX;
    int nY;
};

struct Matrix_140528DA0
{
    float aRows[4][4];
};

struct Vector3_140528DA0
{
    float x;
    float y;
    float z;
};

struct Item_140528DA0
{
    ItemPtr_140528DA0 pItem;                // 0x000
    int n08;                                // 0x008
    Key_140528DA0 t0C;                      // 0x00C
    int n14;
    Name_140528DA0 tName;                 // 0x018
    Matrix_140528DA0 tTransform;            // 0x0D0
    bool b110;                              // 0x110
    char pad111[3];
    Vector3_140528DA0 t114;                 // 0x114
    Vector3_140528DA0 t120;                 // 0x120

    Item_140528DA0(const Item_140528DA0& tOther) : pItem(tOther.pItem), n08(tOther.n08), t0C(tOther.t0C), tName(tOther.tName), tTransform(tOther.tTransform), b110(tOther.b110), t114(tOther.t114), t120(tOther.t120) {}
};
#pragma pack(pop)

// Copy construction: takes a reference to the item and copies the rest.
// 0x0000000140528DA0
Item_140528DA0* sub_0000000140528DA0(Item_140528DA0* pThis, const Item_140528DA0* pOther)
{
    return new (pThis) Item_140528DA0(*pOther);
}
