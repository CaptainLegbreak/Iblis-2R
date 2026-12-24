extern void* g_00000001416FCA28[];   // 0x00000001416FCA28

struct sub_00000001411E8B90_List
{
    void* pFirst;
    void* pLast;
    int nCount;
};

struct sub_00000001411E8B90_Object
{
    const void* pVtbl;                      // 0x00
    void* pUnk08;                           // 0x08
    char pad10[0x20];
    sub_00000001411E8B90_List tList30;      // 0x30
    char pad48[0x10];
    sub_00000001411E8B90_List tList58;      // 0x58
    char pad70[0x08];
    sub_00000001411E8B90_List tList78;      // 0x78
    sub_00000001411E8B90_List tList90;      // 0x90
};

void sub_00000001411E8CE0(sub_00000001411E8B90_Object* pObject);   // 0x00000001411E8CE0

void sub_00000001411EAE30(sub_00000001411E8B90_Object* pObject, const void* pSource);   // 0x00000001411EAE30

// Copy constructor: same defaults as the plain constructor (0x1411E8B90), then copies from the source in 0x1411EAE30.
// 0x00000001411E8C60
sub_00000001411E8B90_Object* sub_00000001411E8C60(sub_00000001411E8B90_Object* pObject, const void* pSource)
{
    pObject->pVtbl = (const char*)g_00000001416FCA28;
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
    sub_00000001411E8CE0(pObject);
    sub_00000001411EAE30(pObject, pSource);
    return pObject;
}
