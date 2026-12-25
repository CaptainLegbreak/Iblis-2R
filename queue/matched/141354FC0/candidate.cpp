extern void* g_000000014171AAB8[];   // 0x000000014171AAB8

// A std::function target copying itself to where it is told: it holds nothing, so only its table of functions is stored.
// 0x0000000141354FC0
void** sub_0000000141354FC0(void* pThis, void** ppWhere)
{
    *ppWhere = g_000000014171AAB8;
    return ppWhere;
}
