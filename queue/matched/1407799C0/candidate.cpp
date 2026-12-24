#include <windows.h>
struct Module_1407799C0
{
    virtual void Slot0();
    virtual void Shutdown();
    char unk0x08[0x20];
    HMODULE hLibrary;               // 0x28
    char unk0x30[8];
    int nState;                     // 0x38
};
struct ModuleList_1407799C0
{
    char unk0x00[0x10];
    Module_1407799C0** ppItems;     // 0x10
    unsigned int nCount;            // 0x18
};
extern ModuleList_1407799C0* g_0000000141CF8E28; // 0x141CF8E28
void sub_0000000140779ED0(Module_1407799C0* pModule); // 0x140779ED0

// 0x1407799C0
bool sub_00000001407799C0(Module_1407799C0* pModule)
{
    unsigned int i = 0;
    for (;;) {
        if (i >= g_0000000141CF8E28->nCount)
            return false;
        if (g_0000000141CF8E28->ppItems[i] == pModule)
            break;
        ++i;
    }
    sub_0000000140779ED0(pModule);
    if (pModule->nState == 1)
        pModule->Shutdown();
    ModuleList_1407799C0* pList = g_0000000141CF8E28;
    pModule->nState = 0;
    unsigned int nLast = pList->nCount - 1;
    pList->nCount = nLast;
    if (i != nLast) {
        unsigned char* pDst = reinterpret_cast<unsigned char*>(&pList->ppItems[i]);
        unsigned char* pSrc = reinterpret_cast<unsigned char*>(&pList->ppItems[nLast]);
        for (int k = 0; k < 8; ++k)
            pDst[k] = pSrc[k];
    }
    if (pModule->hLibrary)
        FreeLibrary(pModule->hLibrary);
    return true;
}
