typedef void (*Free_00000001405A5060)(void*,int);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void** ppBlock);   // 0x0000000140771F10

struct EntryArray_140773090;
void sub_0000000140773090(EntryArray_140773090* pThis);   // 0x0000000140773090
static inline void FreeBlock(void* p)
{
    if (g_0000000141CF8068)
        g_0000000141CF8068(p, 0);
    else
        reinterpret_cast<Free_00000001405A5060>(sub_0000000140771F10)(p, 0);
}

struct Entries_140773520
{
    char aData[0x10];
    ~Entries_140773520() { sub_0000000140773090(reinterpret_cast<EntryArray_140773090*>(this)); }
};
struct Block_140773520
{
    void* pData;
    ~Block_140773520()
    {
        if (pData)
        {
            FreeBlock(pData);
            pData = nullptr;
        }
    }
};
struct Entry_140773520
{
    void* key;                              // 0x00
    Entries_140773520 tEntries;             // 0x08
    Block_140773520 tBlock;                 // 0x18
    void* extra;                            // 0x20
};
struct Array_140773520 { Entry_140773520* pEntries; unsigned int nCount; };

// 0x0000000140773520
void sub_0000000140773520(Array_140773520* self)
{
    if (self->pEntries)
    {
    unsigned int n = self->nCount;
    Entry_140773520* end = self->pEntries + n;
    for (int i = -(int)n; i < 0; ++i)
    {
        end[i].~Entry_140773520();
    }
    }
    if (self->pEntries)
    {
        FreeBlock(self->pEntries);
        self->pEntries = nullptr;
    }
}
