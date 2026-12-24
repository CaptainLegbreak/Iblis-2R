// Fills a buffer from a source: asks the source for a reader and lets it read into a view of the buffer (data,
// element count, stride defaulting to 4) passed as a tagged value; when there is no reader or it fails, zeroes the
// buffer instead (at least 4 bytes).
extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);

struct View_140F3E5E0
{
    void* pData;                            // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nStride;                   // 0x0C
};

// A value tagged with its kind; 0x19 marks a buffer view.
struct Tagged_140F3E5E0
{
    View_140F3E5E0 tView;                   // 0x00
    int nKind;                              // 0x10
};

struct Reader_140F3E5E0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual bool Read(View_140F3E5E0* pView);
};

struct Source_140F3E5E0
{
    virtual void Slot0();
    virtual Reader_140F3E5E0* GetReader();
};

struct Buffer_140F3E5E0
{
    void* pData;                            // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nStride;                   // 0x0C (0 means 4)
};

// 0x0000000140F3E5E0
void sub_0000000140F3E5E0(Buffer_140F3E5E0* pBuffer, Source_140F3E5E0* pSource)
{
    void* pData = pBuffer->pData;
    unsigned int nCount = pBuffer->nCount;
    unsigned int nStride = pBuffer->nStride ? pBuffer->nStride : 4;
    Tagged_140F3E5E0 tValue;
    tValue.tView.pData = pData;
    tValue.tView.nCount = nCount;
    tValue.tView.nStride = nStride;
    tValue.nKind = 0x19;
    Reader_140F3E5E0* pReader = pSource->GetReader();
    if (pReader)
    {
        Tagged_140F3E5E0 tCopy = tValue;
        View_140F3E5E0 tView;
        if (tCopy.nKind == 0x19)
            tView = tCopy.tView;
        else
        {
            tView.pData = nullptr;
            tView.nCount = 0;
            tView.nStride = 0;
        }
        if (pReader->Read(&tView))
            return;
    }
    unsigned int nSize = nCount * nStride;
    memset(pData, 0, nSize > 4 ? nSize : 4);
}
