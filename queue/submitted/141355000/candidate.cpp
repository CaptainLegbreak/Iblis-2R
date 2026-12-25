extern void* g_000000014171AD28[];   // 0x000000014171AD28

// A std::function target copying itself to where it is told: it holds nothing, so only its table of functions is stored.
// 0x0000000141355000
void** sub_0000000141355000(void* pThis, void** ppWhere)
{
    *ppWhere = g_000000014171AD28;
    return ppWhere;
}
