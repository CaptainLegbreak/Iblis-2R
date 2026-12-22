// Constructor: the base part (vtable 0x1417320E0) takes the owner, its context and a pointer to this object's own
// member storage at +0x40; the derived part (vtable 0x141755EA0) then constructs that member and clears +0x88.
extern const char g_00000001417320E0[];   // 0x00000001417320E0
extern const char g_0000000141755EA0[];   // 0x0000000141755EA0

struct Owner_1407EA4E0
{
    void* p00;
    void* pContext;                             // 0x08
};

struct Member_140F78AC0
{
    Member_140F78AC0();   // 0x00000001407EA790
    char aData[0x48];
};

struct Base_1407EA4E0
{
    const void* pVtbl;                          // 0x00
    int nType;                                  // 0x08
    void* pUser;                                // 0x10
    void* pStorage;                             // 0x18
    Owner_1407EA4E0* pOwner;                    // 0x20
    int nIndex;                                 // 0x28
    void* pArg;                                 // 0x30
    void* pContext;                             // 0x38

    Base_1407EA4E0(int nTypeIn, Owner_1407EA4E0* pOwnerIn, void* pArgIn, void* pUserIn, void* pStorageIn)
    {
        nType = nTypeIn;
        pVtbl = g_00000001417320E0;
        pUser = pUserIn;
        pStorage = pStorageIn;
        pOwner = pOwnerIn;
        nIndex = -1;
        pArg = pArgIn;
        pContext = pOwnerIn ? pOwnerIn->pContext : nullptr;
    }
};

// Stands in for the compiler's vtable store: the derived vtable is in place before the members are constructed.
struct Derived_1407EA4E0 : Base_1407EA4E0
{
    Derived_1407EA4E0(Owner_1407EA4E0* pOwnerIn, void* pArgIn, void* pUserIn, void* pStorageIn)
        : Base_1407EA4E0(0, pOwnerIn, pArgIn, pUserIn, pStorageIn)
    {
        pVtbl = g_0000000141755EA0;
    }
};

struct Object_1407EA4E0 : Derived_1407EA4E0
{
    Member_140F78AC0 tMember;                   // 0x40
    void* p88;                                  // 0x88

    Object_1407EA4E0(Owner_1407EA4E0* pOwnerIn, void* pArgIn, void* pUserIn);
};

// 0x00000001407EA4E0
Object_1407EA4E0::Object_1407EA4E0(Owner_1407EA4E0* pOwnerIn, void* pArgIn, void* pUserIn)
    : Derived_1407EA4E0(pOwnerIn, pArgIn, pUserIn, &tMember), p88(nullptr)
{
}
