extern "C" void* memset(void*, int, unsigned long long);
#pragma intrinsic(memset)
void sub_0000000140A7CCF0(void* pMember);   // 0x0000000140A7CCF0
extern void* g_00000001417CBD98[];   // 0x00000001417CBD98
struct Message_0000000141175800
{
    const void* pVtbl;                              // 0x00
    void* internal_metadata;                        // 0x08
    unsigned int has_bits[1];                       // 0x10
    int nCachedSize;                                // 0x14
    unsigned int f_18;                              // 0x18

    __forceinline Message_0000000141175800() : pVtbl(g_00000001417CBD98), internal_metadata(nullptr)
    {
        nCachedSize = 0;
        f_18 = 0;
        memset(has_bits, 0, sizeof(has_bits));
    }
    __forceinline ~Message_0000000141175800()
    {
        pVtbl = g_00000001417CBD98;
        sub_0000000140A7CCF0(&internal_metadata);
    }
    void set_18(unsigned int n) { has_bits[0] |= 1; f_18 = n; }
};
extern void* g_00000001417CBF80[];   // 0x00000001417CBF80
struct Message_00000001411765B0
{
    const void* pVtbl;                              // 0x00
    void* internal_metadata;                        // 0x08
    unsigned int has_bits[1];                       // 0x10
    int nCachedSize;                                // 0x14
    unsigned int f_18;                              // 0x18
    unsigned int f_1C;                              // 0x1C
    unsigned int f_20;                              // 0x20

    __forceinline Message_00000001411765B0() : pVtbl(g_00000001417CBF80), internal_metadata(nullptr)
    {
        nCachedSize = 0;
        f_18 = 0;
        f_1C = 0;
        f_20 = 0;
        memset(has_bits, 0, sizeof(has_bits));
    }
    __forceinline ~Message_00000001411765B0()
    {
        pVtbl = g_00000001417CBF80;
        sub_0000000140A7CCF0(&internal_metadata);
    }
    void set_18(unsigned int n) { has_bits[0] |= 1; f_18 = n; }
    void set_1C(unsigned int n) { has_bits[0] |= 2; f_1C = n; }
    void set_20(unsigned int n) { has_bits[0] |= 4; f_20 = n; }
};
struct EntityId_1410F3440
{
    char aUnknown00[0x18];
    unsigned long long nHigh;                       // 0x18, the type in its top byte, for a game account the region and the program
    unsigned long long nLow;                        // 0x20

    unsigned long long GetHigh() const { return nHigh; }
    unsigned long long GetLow() const { return nLow; }
};
static __forceinline bool IsSet(const EntityId_1410F3440& t) { return t.GetLow() != 0 || (t.GetHigh() & 0xFFFFFFFFFFFFFFull) != 0; }
static __forceinline unsigned int GetType(const EntityId_1410F3440& t) { return (unsigned int)(t.GetHigh() >> 56); }

// An account's id, when the entity is one.
static __forceinline bool ToAccount(const EntityId_1410F3440& t, Message_0000000141175800& tOut)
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
static __forceinline bool ToGameAccount(const EntityId_1410F3440& t, Message_00000001411765B0& tOut)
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
struct Owner_00000001410F3120;
struct Lock_00000001410F3120;
void* sub_00000001410F3120(Owner_00000001410F3120* pOwner, const Message_0000000141175800& tAccount, void* pUnused, Lock_00000001410F3120* pLock);   // 0x00000001410F3120
struct Owner_00000001410F32E0;
struct Lock_00000001410F32E0;
void* sub_00000001410F32E0(Owner_00000001410F32E0* pOwner, const Message_00000001411765B0& tAccount, void* pUnused, Lock_00000001410F32E0* pLock);   // 0x00000001410F32E0
void sub_0000000140BD1C10(const char* szCategory, int nLevel, const char* szFunction, int nLine, const char* szFormat, ...);   // 0x0000000140BD1C10

// Finds the presence kept for an entity, an account or a game account; logs any other type.
// 0x00000001410F3440
void* sub_00000001410F3440(Owner_00000001410F3120* pOwner, const EntityId_1410F3440& tId, void* pUnused, Lock_00000001410F3120* pLock)
{
    Message_0000000141175800 tAccount;
    if (ToAccount(tId, tAccount))
        return sub_00000001410F3120(pOwner, tAccount, nullptr, pLock);
    Message_00000001411765B0 tGame;
    if (ToGameAccount(tId, tGame))
        return sub_00000001410F32E0((Owner_00000001410F32E0*)pOwner, tGame, nullptr, (Lock_00000001410F32E0*)pLock);
    sub_0000000140BD1C10("\"bgs_client\"", 4, "<>", 0, "Could not convert entity id to valid presence type");
    return nullptr;
}
