// Looks a key up through a search with a 16-entry inline work list; returns 0 and the hit, or 2 when nothing matched.
struct sub_00000001402EACE0_Value
{
    int nA;
    int nB;
    int nC;
};
sub_00000001402EACE0_Value* sub_00000001402EACE0(sub_00000001402EACE0_Value* pValue);   // 0x00000001402EACE0

struct IAllocator_140AF42E0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

struct Entry_140AF42E0
{
    sub_00000001402EACE0_Value tValue;      // 0x00
    int nPad0C;                             // 0x0C
    Entry_140AF42E0() { sub_00000001402EACE0(&tValue); }
};

struct Hit_140AF42E0
{
    unsigned long long n0;
    unsigned long long n8;
};

struct Store_140AF42E0
{
    IAllocator_140AF42E0* pAllocator;       // 0x00
    void* pContext;                         // 0x08
    Store_140AF42E0() = default;
    Store_140AF42E0(const Store_140AF42E0& t) : pAllocator(t.pAllocator), pContext(t.pContext) {}
};

struct Search_140AF42E0
{
    Store_140AF42E0 tStore;                 // 0x00
    bool bFound;                            // 0x10
    Hit_140AF42E0 tHit;                     // 0x18
    Entry_140AF42E0 aInline[16];            // 0x28
    Entry_140AF42E0* pData;                 // 0x128
    unsigned int nSize;                     // 0x130
    unsigned int nCapacity;                 // 0x134

    Search_140AF42E0(const Store_140AF42E0& tSource) : tStore(tSource), bFound(false), tHit()
    {
        pData = aInline;
        nSize = 0;
        nCapacity = 16;
    }
    ~Search_140AF42E0()
    {
        Entry_140AF42E0* p = pData;
        if (p != aInline && p)
            tStore.pAllocator->Free((char*)p - 8);
    }
};

struct Key_140AF42E0;
struct Index_140AF42E0 : Store_140AF42E0
{
    void sub_0000000140AF5D00(Key_140AF42E0* pKey, Search_140AF42E0* pSearch, void* pArg3, void* pArg4);   // 0x0000000140AF5D00
    int Find(Key_140AF42E0* pKey, Hit_140AF42E0* pHit);
};

// Inferred: the parameter goes to its uses through a small class with a constructor. That leaves its argument slot free, and the
// image saves a register there.
template<class T>
struct ParamHold
{
    T v;

    ParamHold(T p) : v(p) {}
};

// 0x0000000140AF42E0
int Index_140AF42E0::Find(Key_140AF42E0* pKey, Hit_140AF42E0* pHit)
{
    ParamHold<Key_140AF42E0*> t_pKey(pKey);
    Search_140AF42E0 tSearch(*this);
    sub_0000000140AF5D00(t_pKey.v, &tSearch, nullptr, nullptr);
    int nResult = 0;
    if (!tSearch.bFound)
        nResult = 2;
    else
        *pHit = tSearch.tHit;
    return nResult;
}
