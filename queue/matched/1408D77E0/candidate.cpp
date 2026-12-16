// Releases the eight owned objects at 0x28 to 0x60, last first, through sub_000000014084CCB0.
void sub_000000014084CCB0(void* pObject);   // 0x000000014084CCB0

struct Owned_1408D77E0
{
    void* pObject;

    ~Owned_1408D77E0()
    {
        if (pObject)
            sub_000000014084CCB0(pObject);
    }
};

struct Object_1408D77E0
{
    char aUnk00[0x28];
    Owned_1408D77E0 tOwned28;                // 0x28
    Owned_1408D77E0 tOwned30;                // 0x30
    Owned_1408D77E0 tOwned38;                // 0x38
    Owned_1408D77E0 tOwned40;                // 0x40
    Owned_1408D77E0 tOwned48;                // 0x48
    Owned_1408D77E0 tOwned50;                // 0x50
    Owned_1408D77E0 tOwned58;                // 0x58
    Owned_1408D77E0 tOwned60;                // 0x60
};

// 0x00000001408D77E0
void sub_00000001408D77E0(Object_1408D77E0* pObject)
{
    pObject->~Object_1408D77E0();
}
