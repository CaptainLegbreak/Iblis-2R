typedef void (*Free_0000000140614050)(void*,int);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void** ppBlock);   // 0x00000001407E3030

struct EntryArray_1407E41B0;
void sub_00000001407E41B0(EntryArray_1407E41B0* pThis);   // 0x00000001407E41B0
static inline void FreeBlock(void* p)
{
    if (g_0000000141DE7278)
        g_0000000141DE7278(p, 0);
    else
        reinterpret_cast<Free_0000000140614050>(sub_00000001407E3030)(p, 0);
}

struct Entries_1407E4640
{
    char aData[0x10];
    ~Entries_1407E4640() { sub_00000001407E41B0(reinterpret_cast<EntryArray_1407E41B0*>(this)); }
};
struct Block_1407E4640
{
    void* pData;
    ~Block_1407E4640()
    {
        if (pData)
        {
            FreeBlock(pData);
            pData = nullptr;
        }
    }
};
struct Entry_1407E4640
{
    void* key;                              // 0x00
    Entries_1407E4640 tEntries;             // 0x08
    Block_1407E4640 tBlock;                 // 0x18
    void* extra;                            // 0x20
};
struct Array_1407E4640 { Entry_1407E4640* pEntries; unsigned int nCount; };

// 0x00000001407E4640
void sub_00000001407E4640(Array_1407E4640* self)
{
    if (self->pEntries)
    {
    unsigned int n = self->nCount;
    Entry_1407E4640* end = self->pEntries + n;
    for (int i = -(int)n; i < 0; ++i)
    {
        end[i].~Entry_1407E4640();
    }
    }
    if (self->pEntries)
    {
        FreeBlock(self->pEntries);
        self->pEntries = nullptr;
    }
}
