typedef void (*Free_00000001405A5060)(void*,int);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void** ppBlock);   // 0x0000000140771F10

struct Entry_140E89B70 { void* pData; void* p08; void* p10; };
struct Array_140E89B70 { Entry_140E89B70* pEntries; unsigned int nCount; };

static inline void FreeBlock(void* p)
{
    if (g_0000000141CF8068)
        g_0000000141CF8068(p, 0);
    else
        reinterpret_cast<Free_00000001405A5060>(sub_0000000140771F10)(p, 0);
}

// 0x0000000140E89B70
void sub_0000000140E89B70(Array_140E89B70* self)
{
    if (self->pEntries)
    {
        unsigned int nCount = self->nCount;
        Entry_140E89B70* pEnd = self->pEntries + nCount;
        int nDelta = 0 - (int)nCount;
        for (long long j = nDelta; j < 0; ++j)
        {
            Entry_140E89B70* pEntry = &pEnd[j];
            if (pEntry->pData)
            {
                FreeBlock(pEntry->pData);
                pEntry->pData = nullptr;
            }
        }
    }
    if (self->pEntries)
    {
        FreeBlock(self->pEntries);
        self->pEntries = nullptr;
    }
}
