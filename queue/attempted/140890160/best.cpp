// iblis: std:c++17
// Hands out a block of an upload buffer: the current page is used while the aligned block fits; otherwise a free
// page is taken (or a new one created and mapped), and the full page is moved to the list for the current frame.
struct BufferDesc_140890160
{
    BufferDesc_140890160() : nType(0), nFlags(0x1007), nReserved(0), nSize(0), nStride(0) {}

    unsigned char nType;                    // 0x00
    unsigned int nFlags;                    // 0x04
    unsigned int nReserved;                 // 0x08
    unsigned int nSize;                     // 0x0C
    unsigned int nStride;                   // 0x10
};

struct Status_140890160
{
    bool bFailed;
};

struct Allocator_140890160
{
    virtual void Free(void* pMemory);
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};

struct Device_140890160
{
    virtual void Vf00();
    virtual void Vf08();
    virtual Status_140890160 CreateBuffer(const BufferDesc_140890160* pDesc, unsigned char nUsage, void** pHandle);
    virtual void Vf18();
    virtual void Vf20();
    virtual void Vf28();
    virtual void Vf30();
    virtual void Vf38();
    virtual void Vf40();
    virtual void Vf48();
    virtual void Vf50();
    virtual void Vf58();
    virtual void Vf60();
    virtual unsigned char* Map(void* hHandle, void* pRange, void* pReserved);

    void* pContext;                         // 0x08
    Allocator_140890160* pAllocator;        // 0x10
};

struct ListNode_140890160
{
    void Reset()
    {
        pNext = this;
        pPrev = this;
    }

    ListNode_140890160* pNext;
    ListNode_140890160* pPrev;
};

struct Page_140890160 : ListNode_140890160
{
    void Init()
    {
        Reset();
        hBuffer = nullptr;
        pMapped = nullptr;
        nUsed = 0;
        nPad = 0;
    }

    void* hBuffer;                          // 0x10
    unsigned int nUsed;                     // 0x18
    unsigned int nPad;                      // 0x1C
    unsigned char* pMapped;                 // 0x20
};

struct Block_140890160
{
    void* hBuffer;                          // 0x00
    unsigned char* pData;                   // 0x08
    unsigned int nOffset;                   // 0x10
    unsigned int nSize;                     // 0x14
};

struct UploadBuffer_140890160
{
    Page_140890160* pCurrent;               // 0x00
    Device_140890160* pDevice;              // 0x08
    ListNode_140890160 tFree;               // 0x10
    int nFreeCount;                         // 0x20
    ListNode_140890160 aFrames[3];          // 0x28
    unsigned int nFrame;                    // 0x58
    unsigned int nPageSize;                 // 0x5C
    int nPageCount;                         // 0x60

    Page_140890160* GetFreePage()
    {
        Page_140890160* pPage = (Page_140890160*)tFree.pNext;
        if (pPage != &tFree)
        {
            pPage->pPrev->pNext = pPage->pNext;
            pPage->pNext->pPrev = pPage->pPrev;
            pPage->pPrev = pPage;
            pPage->pNext = pPage;
            --nFreeCount;
            return pPage;
        }

        void* hBuffer;
        BufferDesc_140890160 tDesc;
        tDesc.nSize = nPageSize;
        if (pDevice->CreateBuffer(&tDesc, 9, &hBuffer).bFailed)
            return nullptr;

        pPage = (Page_140890160*)pDevice->pAllocator->Alloc(sizeof(Page_140890160), 8);
        pPage->Init();
        pPage->hBuffer = hBuffer;
        pPage->pMapped = pDevice->Map(hBuffer, nullptr, nullptr);
        ++nPageCount;
        return pPage;
    }

    Block_140890160 Allocate(unsigned int nSize, unsigned int nAlign);
};

// 0x0000000140890160
Block_140890160 UploadBuffer_140890160::Allocate(unsigned int nSize, unsigned int nAlign)
{
    Page_140890160* pPage = pCurrent;
    unsigned int nOffset;
    if (pPage)
    {
        const unsigned int nEnd = pPage->nUsed + nAlign - 1;
        nOffset = nEnd - nEnd % nAlign;
    }
    if (!pPage || (nSize > 0 ? nSize : 0) + nOffset > nPageSize)
    {
        pPage = GetFreePage();
        if (!pPage)
        {
            Block_140890160 tEmpty;
            tEmpty.hBuffer = nullptr;
            tEmpty.pData = nullptr;
            tEmpty.nOffset = 0;
            tEmpty.nSize = 0;
            return tEmpty;
        }

        pPage->nUsed = 0;
        if (Page_140890160* pFull = pCurrent)
        {
            ListNode_140890160* pList = &aFrames[nFrame];
            pFull->pPrev->pNext = pFull->pNext;
            pFull->pNext->pPrev = pFull->pPrev;
            pFull->pPrev = pList->pPrev;
            pFull->pNext = pList;
            pList->pPrev = pFull;
            pFull->pPrev->pNext = pFull;
        }
        pCurrent = pPage;
        nOffset = 0;
    }

    Block_140890160 tBlock;
    tBlock.nOffset = nOffset;
    pPage->nUsed = nOffset + nSize;
    tBlock.hBuffer = pPage->hBuffer;
    tBlock.pData = pPage->pMapped + nOffset;
    tBlock.nSize = nSize;
    return tBlock;
}
