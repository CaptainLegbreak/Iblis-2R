extern void* g_000000014171AC08[];   // 0x000000014171AC08

// A std::function target copying itself to where it is told: it holds nothing, so only its table of functions is stored.
// 0x00000001413550A0
void** sub_00000001413550A0(void* pThis, void** ppWhere)
{
    *ppWhere = g_000000014171AC08;
    return ppWhere;
}
