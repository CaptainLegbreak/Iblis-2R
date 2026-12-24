extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_00000001416A4EC0[];   // 0x00000001416A4EC0
void* Value_140C05420(void* pTo, const void* pFrom);   // 0x0000000140C05420

inline void* operator new(unsigned __int64, void* pWhere) { return pWhere; }

struct Value_140C04E50
{
    void* pad[9];
    Value_140C04E50(const Value_140C04E50& other) { Value_140C05420(this, &other); }
};

struct Data_140C04E50
{
    Value_140C04E50 tValue;       // +0x00
    void* pContext;         // +0x48
};

struct Base_140C04E50
{
    void** pVtable;
    Base_140C04E50() { pVtable = g_000000014162B7F8; }
};

struct Object_140C04E50 : Base_140C04E50
{
    void* pOwner;           // +0x08
    Data_140C04E50 tData;         // +0x10

    Object_140C04E50(const Object_140C04E50& other)
        : pOwner(other.pOwner), tData(other.tData)
    {
        pVtable = g_00000001416A4EC0;
    }
    Object_140C04E50* CopyTo(Object_140C04E50* pOut) const;
};

// 0x0000000140C04E50
Object_140C04E50* Object_140C04E50::CopyTo(Object_140C04E50* pOut) const
{
    __assume(pOut != 0);
    return new (pOut) Object_140C04E50(*this);
}
