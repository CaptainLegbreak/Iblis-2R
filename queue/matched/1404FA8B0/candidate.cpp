// iblis: std:c++17
struct IMemory_14054D440
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IMemory_14054D440* sub_0000000140B3AC60();   // 0x0000000140B3AC60
// iblis: differs the same function, seen through the types this unit names

struct Resource_1408AAD30
{
    void Release();   // 0x00000001408AAD30
};

struct String_14025D300
{
    char* pText;                            // 0x00
    unsigned long long nLength;             // 0x08
    long long nRoom;                        // 0x10
    char aText[0xA0];                       // 0x18

    __forceinline ~String_14025D300()
    {
        if (nRoom >= 0)
        {
            void* const pOld = pText;
            sub_0000000140B3AC60()->Free(pOld);
        }
    }
};
struct Triple_14054D440
{
    float x;
    float y;
    float z;
};
struct IntPair_14054D440
{
    int x;
    int y;

    bool operator==(const IntPair_14054D440& t) const { return x == t.x && y == t.y; }
};
struct alignas(16) Frame_14054D440
{
    float a[4][4];
};
struct Owner_14054D440
{
    Resource_1408AAD30* pObject;            // 0x00

    __forceinline ~Owner_14054D440()
    {
        if (pObject)
            pObject->Release();
    }
};
struct Item_140528E70;
Item_140528E70* sub_0000000140528E70(Item_140528E70* pThis, Item_140528E70* pOther);   // 0x0000000140528E70

struct Item_14054D440
{
    Owner_14054D440 tOwner;                 // 0x00
    int n08;                                // 0x08
    IntPair_14054D440 t0C;                  // 0x0C
    String_14025D300 tText;                 // 0x18
    Frame_14054D440 tFrame;                 // 0xD0
    bool b110;                              // 0x110
    Triple_14054D440 t114;                  // 0x114
    Triple_14054D440 t120;                  // 0x120

    Item_14054D440(const Item_14054D440& t);   // 0x0000000140528DA0
    __forceinline Item_14054D440& operator=(Item_14054D440&& t)
    {
        sub_0000000140528E70((Item_140528E70*)this, (Item_140528E70*)&t);
        return *this;
    }
};
static_assert(sizeof(Item_14054D440) == 0x130, "");

struct Vector_1404FA8B0
{
    Item_14054D440* pData;                  // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10

    __forceinline Item_14054D440* begin() { return pData; }
    __forceinline Item_14054D440* end() { return pData + nSize; }
};
void* sub_000000014050C990(long long* pVector, void* pFirst, void* pLast);   // 0x000000014050C990

struct Unit;
struct D2UnitStrc;
struct D2ActiveRoomStrc
{
    char pad00[0x90];
    IntPair_14054D440 tPlace;               // 0x90
};
Unit* sub_000000014006B290(unsigned int nPlace);   // 0x000000014006B290
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x0000000140237CA0
extern int g_PlayerIndex;   // 0x0000000141DD2314

struct Object_1404FA8B0
{
    char pad00[0x1558];
    Vector_1404FA8B0 tItems;                // 0x1558
};

// Moves what stays to the front and returns its end.
template <class T, class F>
__forceinline T* RemoveIf(T* p, T* pEnd, F f)
{
    for (; p != pEnd; ++p)
    {
        if (f(*p))
        {
            T* pTo = p;
            while (++p != pEnd)
            {
                if (!f(*p))
                    *pTo++ = static_cast<T&&>(*p);
            }
            return pTo;
        }
    }
    return p;
}

// Drops the items of the place the player is in.
// 0x00000001404FA8B0
void sub_00000001404FA8B0(Object_1404FA8B0* pThis)
{
    if (pThis->tItems.nSize > 0)
    {
        D2UnitStrc* const pPlayer = reinterpret_cast<D2UnitStrc*>(sub_000000014006B290(g_PlayerIndex));
        if (pPlayer)
        {
            D2ActiveRoomStrc* const pRoom = UNITS_GetRoom(pPlayer);
            if (pRoom)
            {
                const int nX = pRoom->tPlace.x; const int nY = pRoom->tPlace.y;
                Vector_1404FA8B0& tItems = pThis->tItems;
                Item_14054D440* const pEnd = tItems.end();
                Item_14054D440* const pNew = RemoveIf(tItems.begin(), pEnd, [nX, nY](Item_14054D440 t) { return t.t0C.x == nX && t.t0C.y == nY; });
                sub_000000014050C990((long long*)&tItems, pNew, pEnd);
            }
        }
    }
}
