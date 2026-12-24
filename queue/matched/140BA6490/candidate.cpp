class __multiple_inheritance Target_140BA6490;

typedef void (Target_140BA6490::*Handler_140BA6490)(void* pBody, void* pData, int nId, void* pArg);

struct Binding_140BA6490
{
    char _pad00[0x08];
    Handler_140BA6490 pfnHandler;   // 0x08
    char _pad18[0x20 - 0x18];
    void* pData;                    // 0x20
    char tBody[0x18];               // 0x28
    Target_140BA6490* pTarget;      // 0x40
};

// 0x0000000140BA6490
void sub_0000000140BA6490(Binding_140BA6490* pBinding, const int* pId, void* pArg)
{
    Handler_140BA6490 pfnHandler = pBinding->pfnHandler;
    (pBinding->pTarget->*pfnHandler)(pBinding->tBody, pBinding->pData, *pId, pArg);
}
