extern "C" void* memset(void*, int, unsigned long long);
#pragma intrinsic(memset)
void sub_0000000140A02FE0(void* pMember);   // 0x0000000140A02FE0
extern void* g_00000001416DE3E8[];   // 0x00000001416DE3E8
struct Message_00000001410F1350
{
    const void* pVtbl;                              // 0x00
    void* internal_metadata;                        // 0x08
    unsigned int has_bits[1];                       // 0x10
    int nCachedSize;                                // 0x14
    unsigned int f_18;                              // 0x18

    __forceinline Message_00000001410F1350() : pVtbl(g_00000001416DE3E8), internal_metadata(nullptr)
    {
        nCachedSize = 0;
        f_18 = 0;
        memset(has_bits, 0, sizeof(has_bits));
    }
    __forceinline ~Message_00000001410F1350()
    {
        pVtbl = g_00000001416DE3E8;
        sub_0000000140A02FE0(&internal_metadata);
    }
    void set_18(unsigned int n) { has_bits[0] |= 1; f_18 = n; }
};
extern void* g_00000001416DE220[];   // 0x00000001416DE220
struct Message_00000001410F2100
{
    const void* pVtbl;                              // 0x00
    void* internal_metadata;                        // 0x08
    unsigned int has_bits[1];                       // 0x10
    int nCachedSize;                                // 0x14
    unsigned int f_18;                              // 0x18
    unsigned int f_1C;                              // 0x1C
    unsigned int f_20;                              // 0x20

    __forceinline Message_00000001410F2100() : pVtbl(g_00000001416DE220), internal_metadata(nullptr)
    {
        nCachedSize = 0;
        f_18 = 0;
        f_1C = 0;
        f_20 = 0;
        memset(has_bits, 0, sizeof(has_bits));
    }
    __forceinline ~Message_00000001410F2100()
    {
        pVtbl = g_00000001416DE220;
        sub_0000000140A02FE0(&internal_metadata);
    }
    void set_18(unsigned int n) { has_bits[0] |= 1; f_18 = n; }
    void set_1C(unsigned int n) { has_bits[0] |= 2; f_1C = n; }
    void set_20(unsigned int n) { has_bits[0] |= 4; f_20 = n; }
};
struct EntityId_14106F160
{
    char aUnknown00[0x18];
    unsigned long long nHigh;                       // 0x18, the type in its top byte, for a game account the region and the program
    unsigned long long nLow;                        // 0x20

    unsigned long long GetHigh() const { return nHigh; }
    unsigned long long GetLow() const { return nLow; }
};
static __forceinline bool IsSet(const EntityId_14106F160& t) { return t.GetLow() != 0 || (t.GetHigh() & 0xFFFFFFFFFFFFFFull) != 0; }
static __forceinline unsigned int GetType(const EntityId_14106F160& t) { return (unsigned int)(t.GetHigh() >> 56); }

// An account's id, when the entity is one.
static __forceinline bool ToAccount(const EntityId_14106F160& t, Message_00000001410F1350& tOut)
{
    if (!IsSet(t))
        return false;
    unsigned int nType = GetType(t);
    if (nType == 0)
        return false;
    tOut.set_18((unsigned int)t.GetLow());
    return nType == 1;
}
// A game account's id with its program and region.
static __forceinline bool ToGameAccount(const EntityId_14106F160& t, Message_00000001410F2100& tOut)
{
    if (!IsSet(t))
        return false;
    unsigned int nType = GetType(t);
    if (nType == 0)
        return false;
    tOut.set_18((unsigned int)t.GetLow());
    tOut.set_20((unsigned char)(t.GetHigh() >> 32));
    tOut.set_1C((unsigned int)t.GetHigh());
    return tOut.f_20 != 0 && tOut.f_1C != 0 && tOut.f_18 != 0 && nType == 2;
}
struct Owner_000000014106EE40;
struct Lock_000000014106EE40;
void* sub_000000014106EE40(Owner_000000014106EE40* pOwner, const Message_00000001410F1350& tAccount, void* pUnused, Lock_000000014106EE40* pLock);   // 0x000000014106EE40
struct Owner_000000014106F000;
struct Lock_000000014106F000;
void* sub_000000014106F000(Owner_000000014106F000* pOwner, const Message_00000001410F2100& tAccount, void* pUnused, Lock_000000014106F000* pLock);   // 0x000000014106F000
void sub_0000000140B57020(const char* szCategory, int nLevel, const char* szFunction, int nLine, const char* szFormat, ...);   // 0x0000000140B57020

// Finds the presence kept for an entity, an account or a game account; logs any other type.
// 0x000000014106F160
void* sub_000000014106F160(Owner_000000014106EE40* pOwner, const EntityId_14106F160& tId, void* pUnused, Lock_000000014106EE40* pLock)
{
    Message_00000001410F1350 tAccount;
    if (ToAccount(tId, tAccount))
        return sub_000000014106EE40(pOwner, tAccount, nullptr, pLock);
    Message_00000001410F2100 tGame;
    if (ToGameAccount(tId, tGame))
        return sub_000000014106F000((Owner_000000014106F000*)pOwner, tGame, nullptr, (Lock_000000014106F000*)pLock);
    sub_0000000140B57020("\"bgs_client\"", 4, "<>", 0, "Could not convert entity id to valid presence type");
    return nullptr;
}
