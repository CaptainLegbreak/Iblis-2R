extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_0000000141792918[];   // 0x0000000141792918
unsigned long long* sub_000000014006B8F0(unsigned long long* pTo, const unsigned long long* pFrom);   // 0x000000014006B8F0

inline void* operator new(unsigned __int64, void* pWhere) { return pWhere; }

struct Text_140C80720
{
    void* pad[8];
    Text_140C80720(const Text_140C80720& other) { ((void*)sub_000000014006B8F0((unsigned long long*)this, (const unsigned long long*)&other)); }
};

struct Base_140C80720
{
    void** pVtable;
    Base_140C80720() { pVtable = g_0000000141717548; }
};

struct Object_140C80720 : Base_140C80720
{
    void* pOwner;          // +0x08
    bool bEnabled;         // +0x10
    Text_140C80720 tText;  // +0x18
    void* pContext;        // +0x58

    Object_140C80720(const Object_140C80720& other)
        : pOwner(other.pOwner), bEnabled(other.bEnabled), tText(other.tText), pContext(other.pContext)
    {
        pVtable = g_0000000141792918;
    }
    Object_140C80720* CopyTo(Object_140C80720* pOut) const;
};

// 0x0000000140C80720
Object_140C80720* Object_140C80720::CopyTo(Object_140C80720* pOut) const
{
    __assume(pOut != 0);
    return new (pOut) Object_140C80720(*this);
}
