extern "C" char _InterlockedExchange8(char volatile* pTarget, char nValue);
#pragma intrinsic(_InterlockedExchange8)

struct Member_000000014006A120
{
    ~Member_000000014006A120();   // 0x000000014006A120
    char aData[0x38];
};

struct Object_00000001407C68F0
{
    Object_00000001407C68F0();   // 0x0000000140069180
    ~Object_00000001407C68F0() { sub_0000000140069EC0(); }
    void sub_0000000140069EC0();   // 0x0000000140069EC0

    char aHead[0x20];                       // 0x00
    Member_000000014006A120 tMember;        // 0x20
};

struct Owner_14091D1F0
{
    void* p00;                              // 0x00
    void* p08;                              // 0x08
    char aUnknown10[0xC8 - 0x10];
    char volatile nState;                   // 0xC8
};

bool sub_00000001407C8A30(Object_00000001407C68F0* pObject, void* p2, void* p3, void* p4);   // 0x00000001407C8A30
void sub_000000014091D280(Owner_14091D1F0* pThis, Object_00000001407C68F0* pObject);   // 0x000000014091D280

// Builds a temporary object from the two arguments and this owner's +0x08, hands it on when that succeeds, then sets
// the state byte to 4.
// 0x000000014091D1F0
void sub_000000014091D1F0(Owner_14091D1F0* pThis, void* p2, void* p3)
{
    Object_00000001407C68F0 tObject;
    if (sub_00000001407C8A30(&tObject, p2, p3, pThis->p08))
        sub_000000014091D280(pThis, &tObject);
    _InterlockedExchange8(&pThis->nState, 4);
}
