extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_00000001416A4F70[];   // 0x00000001416A4F70
void* Value_140C054F0(void* pTo, const void* pFrom);   // 0x0000000140C054F0

inline void* operator new(unsigned __int64, void* pWhere) { return pWhere; }

struct Value_140C05090
{
    void* pad[9];
    Value_140C05090(const Value_140C05090& other) { Value_140C054F0(this, &other); }
};

struct Data_140C05090
{
    Value_140C05090 tValue;       // +0x00
    void* pContext;         // +0x48
};

struct Base_140C05090
{
    void** pVtable;
    Base_140C05090() { pVtable = g_000000014162B7F8; }
};

struct Object_140C05090 : Base_140C05090
{
    void* pOwner;           // +0x08
    Data_140C05090 tData;         // +0x10

    Object_140C05090(const Object_140C05090& other)
        : pOwner(other.pOwner), tData(other.tData)
    {
        pVtable = g_00000001416A4F70;
    }
    Object_140C05090* CopyTo(Object_140C05090* pOut) const;
};

// 0x0000000140C05090
Object_140C05090* Object_140C05090::CopyTo(Object_140C05090* pOut) const
{
    __assume(pOut != 0);
    return new (pOut) Object_140C05090(*this);
}
