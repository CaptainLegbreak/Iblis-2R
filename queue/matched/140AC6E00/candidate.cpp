struct Object_140AC6E00
{
    virtual void Slot0(int nArg);
};

typedef void (*Callback_140AC6E00)(void* pContext, Object_140AC6E00* pObject, void* pArg1, void* pArg2, bool bFlag, void* pArg3, int nArg4);

struct Hooks_140AC6E00
{
    char _pad00[0x08];
    Callback_140AC6E00 pfnNotify;   // 0x08
    void* pContext;                 // 0x10
};

Hooks_140AC6E00* sub_0000000140AB60C0();   // 0x0000000140AB60C0

// 0x0000000140AC6E00
void sub_0000000140AC6E00(Object_140AC6E00* pObject)
{
    pObject->Slot0(0);
    Hooks_140AC6E00* pHooks = sub_0000000140AB60C0();
    pHooks->pfnNotify(pHooks->pContext, pObject, nullptr, nullptr, true, nullptr, 0);
}
