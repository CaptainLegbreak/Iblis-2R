// 0x0000000140F5D060  lane 2r-djd1
// Constructor: the base part (vtable 0x1417320E0) takes the owner, its context and a pointer to this object's own
// member storage at +0x40; the derived part (vtable 0x1417B08A8) then constructs that member and clears +0x88.
extern const char g_00000001417320E0[];   // 0x00000001417320E0
extern const char g_00000001417B08A8[];   // 0x00000001417B08A8

struct Owner_140F5D060
{
    void* p00;
    void* pContext;                             // 0x08
};

struct Member_140F5D060
{
    Member_140F5D060();   // 0x0000000140F5D3F0
    char aData[0x48];
};

struct Base_140F5D060
{
    const void* pVtbl;                          // 0x00
    int nType;                                  // 0x08
    void* pUser;                                // 0x10
    void* pStorage;                             // 0x18
    Owner_140F5D060* pOwner;                    // 0x20
    int nIndex;                                 // 0x28
    void* pArg;                                 // 0x30
    void* pContext;                             // 0x38

    Base_140F5D060(int nTypeIn, Owner_140F5D060* pOwnerIn, void* pArgIn, void* pUserIn, void* pStorageIn)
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
struct Derived_140F5D060 : Base_140F5D060
{
    Derived_140F5D060(Owner_140F5D060* pOwnerIn, void* pArgIn, void* pUserIn, void* pStorageIn)
        : Base_140F5D060(2, pOwnerIn, pArgIn, pUserIn, pStorageIn)
    {
        pVtbl = g_00000001417B08A8;
    }
};

struct Object_140F5D060 : Derived_140F5D060
{
    Member_140F5D060 tMember;                   // 0x40
    void* p88;                                  // 0x88

    Object_140F5D060(Owner_140F5D060* pOwnerIn, void* pArgIn, void* pUserIn);
};

// 0x0000000140F5D060
Object_140F5D060::Object_140F5D060(Owner_140F5D060* pOwnerIn, void* pArgIn, void* pUserIn)
    : Derived_140F5D060(pOwnerIn, pArgIn, pUserIn, &tMember), p88(nullptr)
{
}
