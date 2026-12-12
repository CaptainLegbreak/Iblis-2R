struct Context_1409DB970 { void* p0; void* pOwner; };
struct Key_1409DB970 { void* pOwner; };
int sub_00000001409DC900(Context_1409DB970* pContext, Key_1409DB970* pKey, void* pArg, unsigned int nFlags);   // 0x00000001409DC900
// 0x00000001409DB970
int sub_00000001409DB970(Context_1409DB970* pContext, Key_1409DB970* pKey, void* pArg, unsigned int nFlags)
{
    if (!pContext)
        return 0x25;
    unsigned int nUse = pKey ? nFlags : (nFlags | 3);
    Key_1409DB970* pUse = (nUse & 1) == 0 ? pKey : nullptr;
    if (pUse && pUse->pOwner != pContext->pOwner)
        return 0x23;
    return sub_00000001409DC900(pContext, pUse, pArg, nUse);
}
