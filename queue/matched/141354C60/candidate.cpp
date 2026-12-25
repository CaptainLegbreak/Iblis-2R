extern void* g_000000014171AB18[];   // 0x000000014171AB18

// A std::function target copying itself to where it is told: it holds nothing, so only its table of functions is stored.
// 0x0000000141354C60
void** sub_0000000141354C60(void* pThis, void** ppWhere)
{
    *ppWhere = g_000000014171AB18;
    return ppWhere;
}
