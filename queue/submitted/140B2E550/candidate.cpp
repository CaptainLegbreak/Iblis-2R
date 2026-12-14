struct Owner_0000000140B2E550;

struct ListA_0000000140B2E550
{
    Owner_0000000140B2E550* pOwner;     // 0x00
    void* pData;                        // 0x08
    unsigned long long nSize;           // 0x10

    ListA_0000000140B2E550(Owner_0000000140B2E550* pOwnerIn) : pOwner(pOwnerIn), pData(nullptr), nSize(0) { Reset(0); }
    void Reset(unsigned long long nCount);   // 0x0000000140B2EF20
};

struct ListB_0000000140B2E550
{
    Owner_0000000140B2E550* pOwner;     // 0x00
    void* pData;                        // 0x08
    unsigned long long nSize;           // 0x10

    ListB_0000000140B2E550(Owner_0000000140B2E550* pOwnerIn) : pOwner(pOwnerIn), pData(nullptr), nSize(0) { Init(0); }
    void Init(unsigned long long nCount);   // 0x0000000140B2EFB0
};

struct Part_0000000140B2E550
{
    Part_0000000140B2E550(Owner_0000000140B2E550* pOwner);   // 0x0000000140B24F60
    void* p00;
    void* p08;
    void* p10;
};

struct Base_0000000140B2E550
{
    const void* pVtbl;                  // 0x00
    Owner_0000000140B2E550* pOwner;     // 0x08

    Base_0000000140B2E550(Owner_0000000140B2E550* pOwnerIn, const void* pVtblIn) : pOwner(pOwnerIn) { pVtbl = pVtblIn; }
};

extern const char g_00000001417765B0[];   // 0x00000001417765B0

struct Object_0000000140B2E550 : Base_0000000140B2E550
{
    ListA_0000000140B2E550 tListA;      // 0x10
    ListB_0000000140B2E550 tListB;      // 0x28
    Part_0000000140B2E550 tPart;        // 0x40
    int nState;                         // 0x58

    Object_0000000140B2E550(Owner_0000000140B2E550* pOwnerIn);
};

// Builds the object for its owner: two empty owner-bound lists, the owner-bound part, and a zero state.
// 0x0000000140B2E550
Object_0000000140B2E550::Object_0000000140B2E550(Owner_0000000140B2E550* pOwnerIn)
    : Base_0000000140B2E550(pOwnerIn, g_00000001417765B0), tListA(pOwnerIn), tListB(pOwnerIn), tPart(pOwnerIn), nState(0)
{
}
