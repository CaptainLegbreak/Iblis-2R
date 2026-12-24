struct Owner_0000000140AB4570;

struct ListA_0000000140AB4570
{
    Owner_0000000140AB4570* pOwner;     // 0x00
    void* pData;                        // 0x08
    unsigned long long nSize;           // 0x10

    ListA_0000000140AB4570(Owner_0000000140AB4570* pOwnerIn) : pOwner(pOwnerIn), pData(nullptr), nSize(0) { Reset(0); }
    void Reset(unsigned long long nCount);   // 0x0000000140AB4F40
};

struct ListB_0000000140AB4570
{
    Owner_0000000140AB4570* pOwner;     // 0x00
    void* pData;                        // 0x08
    unsigned long long nSize;           // 0x10

    ListB_0000000140AB4570(Owner_0000000140AB4570* pOwnerIn) : pOwner(pOwnerIn), pData(nullptr), nSize(0) { Init(0); }
    void Init(unsigned long long nCount);   // 0x0000000140AB4FD0
};

struct Part_0000000140AB4570
{
    Part_0000000140AB4570(Owner_0000000140AB4570* pOwner);   // 0x0000000140AAAF60
    void* p00;
    void* p08;
    void* p10;
};

struct Base_0000000140AB4570
{
    const void* pVtbl;                  // 0x00
    Owner_0000000140AB4570* pOwner;     // 0x08

    Base_0000000140AB4570(Owner_0000000140AB4570* pOwnerIn, const void* pVtblIn) : pOwner(pOwnerIn) { pVtbl = pVtblIn; }
};

extern const char g_0000000141689280[];   // 0x0000000141689280

struct Object_0000000140AB4570 : Base_0000000140AB4570
{
    ListA_0000000140AB4570 tListA;      // 0x10
    ListB_0000000140AB4570 tListB;      // 0x28
    Part_0000000140AB4570 tPart;        // 0x40
    int nState;                         // 0x58

    Object_0000000140AB4570(Owner_0000000140AB4570* pOwnerIn);
};

// Builds the object for its owner: two empty owner-bound lists, the owner-bound part, and a zero state.
// 0x0000000140AB4570
Object_0000000140AB4570::Object_0000000140AB4570(Owner_0000000140AB4570* pOwnerIn)
    : Base_0000000140AB4570(pOwnerIn, g_0000000141689280), tListA(pOwnerIn), tListB(pOwnerIn), tPart(pOwnerIn), nState(0)
{
}
