typedef void (*Free_0000000140614050)(void*,int);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void** ppBlock);   // 0x00000001407E3030

struct Entry_140FBD8D0 { void* p00; void* p08; void* pData; };
struct Array_140FBD8D0 { Entry_140FBD8D0* pEntries; unsigned int nCount; };

static inline void FreeBlock(void* p, int nFlags)
{
    if (g_0000000141DE7278)
        g_0000000141DE7278(p, nFlags);
    else
        reinterpret_cast<Free_0000000140614050>(sub_00000001407E3030)(p, nFlags);
}

// 0x0000000140FBD8D0
void sub_0000000140FBD8D0(Array_140FBD8D0* self)
{
    if (self->pEntries)
    {
        unsigned int nCount = self->nCount;
        Entry_140FBD8D0* pEnd = self->pEntries + nCount;
        int nDelta = 0 - (int)nCount;
        for (long long j = nDelta; j < 0; ++j)
        {
            Entry_140FBD8D0* pEntry = &pEnd[j];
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
