extern void* g_000000014171AC68[];   // 0x000000014171AC68

// A std::function target copying itself to where it is told: it holds nothing, so only its table of functions is stored.
// 0x00000001413550E0
void** sub_00000001413550E0(void* pThis, void** ppWhere)
{
    *ppWhere = g_000000014171AC68;
    return ppWhere;
}
