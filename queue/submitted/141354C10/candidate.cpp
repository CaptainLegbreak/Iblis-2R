extern void* g_000000014171AA28[];   // 0x000000014171AA28

// A std::function target copying itself to where it is told: it holds nothing, so only its table of functions is stored.
// 0x0000000141354C10
void** sub_0000000141354C10(void* pThis, void** ppWhere)
{
    *ppWhere = g_000000014171AA28;
    return ppWhere;
}
