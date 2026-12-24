typedef void (*Free_00000001405A5060)(void*,int);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void** ppBlock);   // 0x0000000140771F10

struct Entry_140F39600 { void* p00; void* p08; void* pData; };
struct Array_140F39600 { Entry_140F39600* pEntries; unsigned int nCount; };

static inline void FreeBlock(void* p, int nFlags)
{
    if (g_0000000141CF8068)
        g_0000000141CF8068(p, nFlags);
    else
        reinterpret_cast<Free_00000001405A5060>(sub_0000000140771F10)(p, nFlags);
}

// 0x0000000140F39600
void sub_0000000140F39600(Array_140F39600* self)
{
    if (self->pEntries)
    {
        unsigned int nCount = self->nCount;
        Entry_140F39600* pEnd = self->pEntries + nCount;
        int nDelta = 0 - (int)nCount;
        for (long long j = nDelta; j < 0; ++j)
        {
            Entry_140F39600* pEntry = &pEnd[j];
            if (pEntry->pData)
                FreeBlock(pEntry->pData, 2);
            pEntry->pData = nullptr;
        }
    }
    if (self->pEntries)
    {
        FreeBlock(self->pEntries, 0);
        self->pEntries = nullptr;
    }
}
