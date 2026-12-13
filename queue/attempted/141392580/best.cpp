extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_00000001418025E8[];   // 0x00000001418025E8
void* sub_000000014008D6F0(void* pTo, const void* pFrom);   // 0x000000014008D6F0

inline void* operator new(unsigned __int64, void* pWhere) { return pWhere; }

struct Value_141392580
{
    void* pad[5];
    Value_141392580(const Value_141392580& other) { sub_000000014008D6F0(this, &other); }
};

struct Data_141392580
{
    Value_141392580 tValue;   // +0x00
    void* pFirst;             // +0x28
    void* pSecond;            // +0x30
};

struct Base_141392580
{
    void** pVtable;
    Base_141392580() { pVtable = g_0000000141717548; }
};

struct Object_141392580 : Base_141392580
{
    Data_141392580 tData;   // +0x08

    Object_141392580(const Object_141392580& other) : tData(other.tData) { pVtable = g_00000001418025E8; }
    Object_141392580* CopyTo(Object_141392580* pOut) const;
};

// 0x0000000141392580
Object_141392580* Object_141392580::CopyTo(Object_141392580* pOut) const
{
    __assume(pOut != 0);
    return new (pOut) Object_141392580(*this);
}
