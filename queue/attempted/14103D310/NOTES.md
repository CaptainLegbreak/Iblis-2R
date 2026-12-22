
## 2r-8hy5 (claude), 2026-12-22 04:12:31Z

# 0x14103D310 (chat 2r-8hy5)

SSE array kernel (same family as earlier releases of hand-vectorised loops). Map: arg is {T* pData; int nCount @+8;
int nFlag @+0xC}. nFlag == 0 returns the first 12-byte element (movsd + dword copy). Otherwise it ORs all
nCount*12 bytes together: a 48-byte main loop with three xmm accumulators (orps), then a masked tail of up to 3
16-byte loads using the mask table g_1416D1CF0 indexed by (end - p) & 0xF, then folds the three accumulators with
shufps 0x4E/0x99/0x39 into one 12-byte vector (a bitwise-OR reduction of an array of float3/int3) returned via the
hidden result pointer. Written with explicit SSE intrinsics and a mask table; not attempted beyond the map.
