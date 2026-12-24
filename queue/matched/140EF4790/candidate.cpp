// 0x0000000140EF4790  lane 2r-djd1
// Constructor: the base part (vtable 0x141645A60) takes the owner, its context and a pointer to this object's own
// member storage at +0x40; the derived part (vtable 0x141668D80) then constructs that member and clears +0x88.
extern const char g_0000000141645A60[];   // 0x0000000141645A60
extern const char g_0000000141668D80[];   // 0x0000000141668D80

struct Owner_140EF4790
{
    void* p00;
    void* pContext;                             // 0x08
};

struct Member_140EF4790
{
    Member_140EF4790();   // 0x0000000140779670
    char aData[0x48];
};

struct Base_140EF4790
{
    const void* pVtbl;                          // 0x00
    int nRefs;                                  // 0x08
    void* pUser;                                // 0x10
    void* pStorage;                             // 0x18
    Owner_140EF4790* pOwner;                    // 0x20
    int nIndex;                                 // 0x28
    void* pArg;                                 // 0x30
    void* pContext;                             // 0x38

    Base_140EF4790(Owner_140EF4790* pOwnerIn, void* pArgIn, void* pUserIn, void* pStorageIn)
    {
        nRefs = 1;
        pVtbl = g_0000000141645A60;
        pUser = pUserIn;
        pStorage = pStorageIn;
        pOwner = pOwnerIn;
        nIndex = -1;
        pArg = pArgIn;
        pContext = pOwnerIn ? pOwnerIn->pContext : nullptr;
    }
};

// Stands in for the compiler's vtable store: the derived vtable is in place before the members are constructed.
struct Derived_140EF4790 : Base_140EF4790
{
    Derived_140EF4790(Owner_140EF4790* pOwnerIn, void* pArgIn, void* pUserIn, void* pStorageIn)
        : Base_140EF4790(pOwnerIn, pArgIn, pUserIn, pStorageIn)
    {
        pVtbl = g_0000000141668D80;
    }
};

struct Object_140EF4790 : Derived_140EF4790
{
    Member_140EF4790 tMember;                   // 0x40
    void* p88;                                  // 0x88

    Object_140EF4790(Owner_140EF4790* pOwnerIn, void* pArgIn, void* pUserIn);
};

// 0x0000000140EF4790
Object_140EF4790::Object_140EF4790(Owner_140EF4790* pOwnerIn, void* pArgIn, void* pUserIn)
    : Derived_140EF4790(pOwnerIn, pArgIn, pUserIn, &tMember), p88(nullptr)
{
}
