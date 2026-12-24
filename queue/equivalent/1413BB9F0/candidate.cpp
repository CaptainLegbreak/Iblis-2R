// 0x00000001413BB9F0  move constructor: vtable, then three pointers taken from the source

extern void* g_0000000141727C18[];   // 0x0000000141727C18

struct sub_00000001413BB9F0_Object
{
    void** pVtbl;   // 0x00
    void* pFirst;   // 0x08
    void* pLast;    // 0x10
    void* pEnd;     // 0x18
};

// 0x00000001413BB9F0
sub_00000001413BB9F0_Object* sub_00000001413BB9F0(sub_00000001413BB9F0_Object* pThis, sub_00000001413BB9F0_Object* pOther)
{
    pThis->pVtbl = g_0000000141727C18;
    void* pFirst = pOther->pFirst;
    void* pEnd = pOther->pEnd;
    void* pLast = pOther->pLast;
    pOther->pEnd = nullptr;
    pOther->pLast = nullptr;
    pOther->pFirst = nullptr;
    pThis->pFirst = pFirst;
    pThis->pLast = pLast;
    pThis->pEnd = pEnd;
    return pThis;
}
