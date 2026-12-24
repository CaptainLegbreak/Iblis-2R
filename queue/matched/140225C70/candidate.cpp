struct Entry_140225C70 { char pad[12]; int nState; char tail[28]; };
struct Controller_140225C70 { Entry_140225C70 entries[8]; int nIndex; bool bActive; };
struct Root_140225C70 { int nType; };
#pragma pack(push,4)
struct Object_140225C70 {
    char pad00[0x34]; int nState; char pad38[8]; Root_140225C70* pRoot; unsigned int nFlags;
    char pad4C[0x22C-0x4C];
    unsigned __int64 n22C; unsigned int n234; char pad238[8];
    void* p240; void* p248; char pad250[4]; float f254; float f258; int n25C;
    char pad260[0x388-0x260]; Controller_140225C70* pController;
};
#pragma pack(pop)
struct Settings_077F30 { char pad[12]; int nState; };
extern Settings_077F30* g_0000000141D22448; // 0x0000000141D22448
// 0x0000000140225C70
void sub_0000000140225C70(Object_140225C70* pObject)
{
    if (!pObject) return;
    const unsigned int nFlags = pObject->nFlags & ~32u;
    pObject->nState=0;
    pObject->n22C=0; pObject->n234=0;
    pObject->p248=nullptr; pObject->p240=nullptr;
    pObject->nFlags=nFlags;
    pObject->f254=1.0f; pObject->f258=1.0f; pObject->n25C=0;
    if (pObject->pRoot && pObject->pRoot->nType==0 && (pObject->nFlags&16)) {
        Controller_140225C70* pController=pObject->pController;
        if (pController && pController->bActive) {
            Entry_140225C70* pEntry=&pController->entries[pController->nIndex];
            if (!pEntry->nState) pEntry->nState=g_0000000141D22448->nState;
        }
    }
}
