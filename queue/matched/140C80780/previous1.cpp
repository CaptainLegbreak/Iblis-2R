extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_0000000141792918[];   // 0x0000000141792918
void* sub_0000000140C80D50(void* pTo, const void* pFrom);   // 0x0000000140C80D50

inline void* operator new(unsigned __int64, void* pWhere) { return pWhere; }

struct Value_140C80780
{
    void* pad[9];
    Value_140C80780(const Value_140C80780& other) { sub_0000000140C80D50(this, &other); }
};

struct Data_140C80780
{
    Value_140C80780 tValue;       // +0x00
    void* pContext;         // +0x48
};

struct Base_140C80780
{
    void** pVtable;
    Base_140C80780() { pVtable = g_0000000141717548; }
};

struct Object_140C80780 : Base_140C80780
{
    void* pOwner;           // +0x08
    Data_140C80780 tData;         // +0x10

    Object_140C80780(const Object_140C80780& other)
        : pOwner(other.pOwner), tData(other.tData)
    {
        pVtable = g_0000000141792918;
    }
    Object_140C80780* CopyTo(Object_140C80780* pOut) const;
};

// 0x0000000140C80780
Object_140C80780* Object_140C80780::CopyTo(Object_140C80780* pOut) const
{
    __assume(pOut != 0);
    return new (pOut) Object_140C80780(*this);
}
