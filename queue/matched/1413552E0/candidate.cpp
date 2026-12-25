extern void* g_000000014171A8D8[];   // 0x000000014171A8D8

// A std::function target copying itself to where it is told: it holds nothing, so only its table of functions is stored.
// 0x00000001413552E0
void** sub_00000001413552E0(void* pThis, void** ppWhere)
{
    *ppWhere = g_000000014171A8D8;
    return ppWhere;
}
