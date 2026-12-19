typedef void (*Free_0000000140614050)(void*,int);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void** ppBlock);   // 0x00000001407E3030

struct Entry_1407E4710 { void* key; void* pData; void* extra; };
struct Array_1407E4710 { Entry_1407E4710* pEntries; unsigned int nCount; };

static inline void FreeBlock(void* p)
{
    if (g_0000000141DE7278)
        g_0000000141DE7278(p, 0);
    else
        reinterpret_cast<Free_0000000140614050>(sub_00000001407E3030)(p, 0);
}

// 0x00000001407E4710
void sub_00000001407E4710(Array_1407E4710* self)
{
    if (self->pEntries)
    {
    unsigned int n = self->nCount;
    Entry_1407E4710* end = self->pEntries + n;
    for (int i = -(int)n; i < 0; ++i)
    {
        if (end[i].pData)
        {
            FreeBlock(end[i].pData);
            end[i].pData = nullptr;
        }
    }
    }
    if (self->pEntries)
    {
        FreeBlock(self->pEntries);
        self->pEntries = nullptr;
    }
}
