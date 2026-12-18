// Global operator new: allocates through 0x14120D230 with no alignment and no flags (tail call).

typedef unsigned long long size_t;

void* sub_000000014120D230(size_t nSize, size_t nAlignment, int nFlags);   // 0x000000014120D230

// 0x000000014123AFD0
void* operator new(size_t nSize)
{
    return sub_000000014120D230(nSize, 0, 0);
}
