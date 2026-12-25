extern void* g_000000014171A9C8[];   // 0x000000014171A9C8

// A std::function target copying itself to where it is told: it holds nothing, so only its table of functions is stored.
// 0x0000000141355240
void** sub_0000000141355240(void* pThis, void** ppWhere)
{
    *ppWhere = g_000000014171A9C8;
    return ppWhere;
}
