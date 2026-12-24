extern void* g_00000001416FCA28[];   // 0x00000001416FCA28

struct sub_00000001411E8B90_List
{
    void* pFirst;
    void* pLast;
    int nCount;
};

struct Message_1411E8CE0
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

void sub_00000001411E8CE0(Message_1411E8CE0* pThis);   // 0x00000001411E8CE0

// Constructor: sets the vtable, clears the pointer at 8 and the four lists, then finishes in 0x1411E8CE0.
// 0x00000001411E8B90
Message_1411E8CE0* sub_00000001411E8B90(Message_1411E8CE0* pObject)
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
    return pObject;
}
