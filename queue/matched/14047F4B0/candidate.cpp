#include <string.h>
struct String_1400357E0
{
    void reserve(unsigned long long nRequired);   // 0x000000014005CEA0
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity : 63;
    unsigned long long bNotOwned : 1;
};
struct String_4CB8E0 : String_1400357E0
{
    char storage[1024];
};
// Non-original observed string move/copy prefix and ownership transitions; source reset preserves its data/size exactly as native.
// 0x000000014047F4B0
String_4CB8E0* sub_000000014047F4B0(String_4CB8E0* p, String_1400357E0* source)
{
    p->nSize = 0;
    p->pData = p->storage;
    p->nCapacity = 15;
    p->bNotOwned = 1;
    p->storage[0] = 0;
    auto text = source->pData;
    if (!source->bNotOwned)
    {
        p->pData = text;
        p->bNotOwned = 0;
        p->nSize = source->nSize;
        p->nCapacity = source->nCapacity;
        source->nCapacity = 1023;
        source->bNotOwned = 1;
        return p;
    }
    auto size = source->nSize;
    p->nCapacity = 1023;
    p->reserve(size);
    if (size)
        memcpy(p->pData, text, size);
    p->pData[size] = 0;
    p->nSize = size;
    return p;
}
