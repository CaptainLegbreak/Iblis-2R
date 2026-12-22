extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
struct sub_000000014064B240_Object
{
    char pad0x00[0x10];
    int nValue;                             // 0x10
};

struct sub_000000014064B240_Entry
{
    sub_000000014064B240_Object* pObject;   // 0x00
    void* pUnk08;                           // 0x08
    void* pUnk10;                           // 0x10
};

// 0x0000000141A85EF0
extern sub_000000014064B240_Entry* g_0000000141A85EF0;
// 0x0000000141A85EF8
extern unsigned long long g_0000000141A85EF8;

// 0x000000014064B240
bool sub_000000014064B240(sub_000000014064B240_Object* const* ppObject, int* pValue)
{

    // non-original: compiler barrier, keeps the original order of the statements around it
    _ReadWriteBarrier();
    sub_000000014064B240_Entry* pEnd = (g_0000000141A85EF0) + g_0000000141A85EF8;
    // non-original: held in a one-member struct, which gives the original's register choice
    struct Holder_pKey { sub_000000014064B240_Object* value; };
    Holder_pKey t_pKey;
    t_pKey.value = *ppObject;
    for (sub_000000014064B240_Entry* pEntry = (g_0000000141A85EF0); pEntry != pEnd; ++pEntry)
    {
        if (pEntry->pObject == t_pKey.value)
        {
        // non-original: one more use of the entry, no code, for the order the registers are given out in
        if (pEntry) { _ReadWriteBarrier(); }
            *pValue = pEntry->pObject->nValue;
            return true;
        }
    }
    return false;
}
