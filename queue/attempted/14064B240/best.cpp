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
    sub_000000014064B240_Entry* pBegin = g_0000000141A85EF0;
    sub_000000014064B240_Entry* pEnd = pBegin + g_0000000141A85EF8;
    sub_000000014064B240_Object* pKey = *ppObject;
    for (sub_000000014064B240_Entry* pEntry = pBegin; pEntry != pEnd; ++pEntry)
    {
        if (pEntry->pObject == pKey)
        {
            *pValue = pEntry->pObject->nValue;
            return true;
        }
    }
    return false;
}
