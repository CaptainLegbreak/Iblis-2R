extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_0000000141792978[];   // 0x0000000141792978
void* sub_0000000140C80E20(void* pTo, const void* pFrom);   // 0x0000000140C80E20

inline void* operator new(unsigned __int64, void* pWhere) { return pWhere; }

struct Value_140C809C0
{
    void* pad[9];
    Value_140C809C0(const Value_140C809C0& other) { sub_0000000140C80E20(this, &other); }
};

struct Data_140C809C0
{
    Value_140C809C0 tValue;       // +0x00
    void* pContext;         // +0x48
};

struct Base_140C809C0
{
    void** pVtable;
    Base_140C809C0() { pVtable = g_0000000141717548; }
};

struct Object_140C809C0 : Base_140C809C0
{
    void* pOwner;           // +0x08
    Data_140C809C0 tData;         // +0x10

    Object_140C809C0(const Object_140C809C0& other)
        : pOwner(other.pOwner), tData(other.tData)
    {
        pVtable = g_0000000141792978;
    }
    Object_140C809C0* CopyTo(Object_140C809C0* pOut) const;
};

// 0x0000000140C809C0
Object_140C809C0* Object_140C809C0::CopyTo(Object_140C809C0* pOut) const
{
    __assume(pOut != 0);
    return new (pOut) Object_140C809C0(*this);
}
