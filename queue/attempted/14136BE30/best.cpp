extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_00000001417FECE0[];   // 0x00000001417FECE0
void* sub_00000001400781C0(void* pTo, const void* pFrom);   // 0x00000001400781C0

inline void* operator new(unsigned __int64, void* pWhere) { return pWhere; }

struct Value_14136BE30
{
    unsigned __int64 nState;
    void* pad[4];
    Value_14136BE30(const Value_14136BE30& other) { nState = 1; sub_00000001400781C0(this, &other); }
};

struct Data_14136BE30
{
    Value_14136BE30 tValue;   // +0x00
    void* pContext;           // +0x28
};

struct Base_14136BE30
{
    void** pVtable;
    Base_14136BE30() { pVtable = g_0000000141717548; }
};

struct Object_14136BE30 : Base_14136BE30
{
    Data_14136BE30 tData;   // +0x08

    Object_14136BE30(const Object_14136BE30& other) : tData(other.tData) { pVtable = g_00000001417FECE0; }
    Object_14136BE30* CopyTo(Object_14136BE30* pOut) const;
};

// 0x000000014136BE30
Object_14136BE30* Object_14136BE30::CopyTo(Object_14136BE30* pOut) const
{
    __assume(pOut != 0);
    return new (pOut) Object_14136BE30(*this);
}

