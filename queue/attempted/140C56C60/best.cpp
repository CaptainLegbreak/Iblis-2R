extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_000000014178FFE8[];   // 0x000000014178FFE8
void sub_000000014005D060(void* pTo, const void* pFrom);   // 0x000000014005D060
void* sub_000000014006B8F0(void* pTo, const void* pFrom);   // 0x000000014006B8F0

inline void* operator new(unsigned __int64, void* pWhere) { return pWhere; }

struct First_140C56C60
{
    char pad[0x28];
    First_140C56C60(const First_140C56C60& other) { sub_000000014005D060(this, &other); }
};

struct Second_140C56C60
{
    char pad[0x28];
    Second_140C56C60(const Second_140C56C60& other) { sub_000000014006B8F0(this, &other); }
};

struct Data_140C56C60
{
    First_140C56C60 tFirst;     // +0x00
    Second_140C56C60 tSecond;   // +0x28
};

struct Base_140C56C60
{
    void** pVtable;
    Base_140C56C60() { pVtable = g_0000000141717548; }
};

struct Object_140C56C60 : Base_140C56C60
{
    Data_140C56C60 tData;   // +0x08

    Object_140C56C60(const Object_140C56C60& other) : tData(other.tData) { pVtable = g_000000014178FFE8; }
    Object_140C56C60* CopyTo(Object_140C56C60* pOut) const;
};

// 0x0000000140C56C60
Object_140C56C60* Object_140C56C60::CopyTo(Object_140C56C60* pOut) const
{
    __assume(pOut != 0);
    return new (pOut) Object_140C56C60(*this);
}
