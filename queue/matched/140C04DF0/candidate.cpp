extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_00000001416A4EC0[];   // 0x00000001416A4EC0
unsigned long long* sub_00000001400660D0(unsigned long long* pTo, const unsigned long long* pFrom);   // 0x00000001400660D0

inline void* operator new(unsigned __int64, void* pWhere) { return pWhere; }

struct Text_140C04DF0
{
    void* pad[8];
    Text_140C04DF0(const Text_140C04DF0& other) { ((void*)sub_00000001400660D0((unsigned long long*)this, (const unsigned long long*)&other)); }
};

struct Base_140C04DF0
{
    void** pVtable;
    Base_140C04DF0() { pVtable = g_000000014162B7F8; }
};

struct Object_140C04DF0 : Base_140C04DF0
{
    void* pOwner;          // +0x08
    bool bEnabled;         // +0x10
    Text_140C04DF0 tText;  // +0x18
    void* pContext;        // +0x58

    Object_140C04DF0(const Object_140C04DF0& other)
        : pOwner(other.pOwner), bEnabled(other.bEnabled), tText(other.tText), pContext(other.pContext)
    {
        pVtable = g_00000001416A4EC0;
    }
    Object_140C04DF0* CopyTo(Object_140C04DF0* pOut) const;
};

// 0x0000000140C04DF0
Object_140C04DF0* Object_140C04DF0::CopyTo(Object_140C04DF0* pOut) const
{
    __assume(pOut != 0);
    return new (pOut) Object_140C04DF0(*this);
}
