class __multiple_inheritance Target_140C21160;

typedef void (Target_140C21160::*Handler_140C21160)(void* pBody, void* pData, int nId, void* pArg);

struct Binding_140C21160
{
    char _pad00[0x08];
    Handler_140C21160 pfnHandler;   // 0x08
    char _pad18[0x20 - 0x18];
    void* pData;                    // 0x20
    char tBody[0x18];               // 0x28
    Target_140C21160* pTarget;      // 0x40
};

// 0x0000000140C21160
void sub_0000000140C21160(Binding_140C21160* pBinding, const int* pId, void* pArg)
{
    Handler_140C21160 pfnHandler = pBinding->pfnHandler;
    (pBinding->pTarget->*pfnHandler)(pBinding->tBody, pBinding->pData, *pId, pArg);
}
