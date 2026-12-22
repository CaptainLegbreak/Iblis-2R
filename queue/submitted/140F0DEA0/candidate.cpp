typedef void (*Free_0000000140614050)(void*,int);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void** ppBlock);   // 0x00000001407E3030

struct Entry_140F0DEA0 { void* pData; void* p08; void* p10; };
struct Array_140F0DEA0 { Entry_140F0DEA0* pEntries; unsigned int nCount; };

static inline void FreeBlock(void* p)
{
    if (g_0000000141DE7278)
        g_0000000141DE7278(p, 0);
    else
        reinterpret_cast<Free_0000000140614050>(sub_00000001407E3030)(p, 0);
}

// 0x0000000140F0DEA0
void sub_0000000140F0DEA0(Array_140F0DEA0* self)
{
    if (self->pEntries)
    {
        unsigned int nCount = self->nCount;
        Entry_140F0DEA0* pEnd = self->pEntries + nCount;
        int nDelta = 0 - (int)nCount;
        for (long long j = nDelta; j < 0; ++j)
        {
            Entry_140F0DEA0* pEntry = &pEnd[j];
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
