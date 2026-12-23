extern void* g_00000001417EA208[];   // 0x00000001417EA208

struct sub_000000014126D530_List
{
    void* pFirst;
    void* pLast;
    int nCount;
};

struct sub_000000014126D530_Object
{
    const void* pVtbl;                      // 0x00
    void* pUnk08;                           // 0x08
    char pad10[0x20];
    sub_000000014126D530_List tList30;      // 0x30
    char pad48[0x10];
    sub_000000014126D530_List tList58;      // 0x58
    char pad70[0x08];
    sub_000000014126D530_List tList78;      // 0x78
    sub_000000014126D530_List tList90;      // 0x90
};

void sub_000000014126D680(sub_000000014126D530_Object* pObject);   // 0x000000014126D680

void sub_000000014126F7D0(sub_000000014126D530_Object* pObject, const void* pSource);   // 0x000000014126F7D0

// Copy constructor: same defaults as the plain constructor (0x14126D530), then copies from the source in 0x14126F7D0.
// 0x000000014126D600
sub_000000014126D530_Object* sub_000000014126D600(sub_000000014126D530_Object* pObject, const void* pSource)
{
    pObject->pVtbl = (const char*)g_00000001417EA208;
    pObject->pUnk08 = nullptr;
    pObject->tList30.pFirst = nullptr;
    pObject->tList30.pLast = nullptr;
    pObject->tList30.nCount = 0;
    pObject->tList58.pFirst = nullptr;
    pObject->tList58.pLast = nullptr;
    pObject->tList58.nCount = 0;
    pObject->tList78.pFirst = nullptr;
    pObject->tList78.pLast = nullptr;
    pObject->tList78.nCount = 0;
    pObject->tList90.pFirst = nullptr;
    pObject->tList90.pLast = nullptr;
    pObject->tList90.nCount = 0;
    sub_000000014126D680(pObject);
    sub_000000014126F7D0(pObject, pSource);
    return pObject;
}
