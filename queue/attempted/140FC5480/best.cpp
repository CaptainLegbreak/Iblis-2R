// Takes a description if its two sizes agree and, when the target reports a non-empty size, the description's size
// is that size; keeps the description and views of two of its arrays.

struct Vector2_140FC5480
{
    float fX;
    float fY;
};

struct Sizer_140FC5480
{
    virtual void Slot0();
    virtual Vector2_140FC5480 GetSize();
};

struct View_140FC5480
{
    void* pData;                // 0x00
    unsigned int nCount;        // 0x08

    View_140FC5480() : pData(nullptr), nCount(0) {}
    View_140FC5480(void* pData, unsigned int nCount) : pData(pData), nCount(nCount) {}
};

struct Array_140FC5480
{
    void* pData;                // 0x00
    unsigned int nCount;        // 0x08

    View_140FC5480 GetView() const { return View_140FC5480(pData, nCount); }
};

struct Desc_140FC5480
{
    unsigned int aSize[2];              // 0x00
    char aUnknown008[0x38 - 0x08];
    Array_140FC5480 tArray38;           // 0x38
    unsigned int aOtherSize[2];         // 0x48
    char aUnknown050[0xC0 - 0x50];
    Array_140FC5480 tArrayC0;           // 0xC0
};

struct Target_140FC5480
{
    char aUnknown00[0x18];
    Sizer_140FC5480* pSizer;            // 0x18
    char aUnknown20[0x30 - 0x20];
    Desc_140FC5480* pDesc;              // 0x30
    View_140FC5480 tView38;             // 0x38
    unsigned int* pOtherSize;           // 0x48
    View_140FC5480 tView50;             // 0x50

    bool SetDesc(Desc_140FC5480* pDesc);
};

// 0x0000000140FC5480
bool Target_140FC5480::SetDesc(Desc_140FC5480* pNewDesc)
{
    pDesc = nullptr;
    tView38 = View_140FC5480();
    pOtherSize = nullptr;
    tView50 = View_140FC5480();

    for (unsigned int i = 0; i < 2; ++i)
    {
        if (pNewDesc->aSize[i] != pNewDesc->aOtherSize[i])
            return false;
    }

    if (!pNewDesc->aSize[0] && !pNewDesc->aSize[1])
        return true;

    if (pSizer)
    {
        Vector2_140FC5480 tSize = pSizer->GetSize();
        if (tSize.fX * tSize.fY != 0.0f)
        {
            Vector2_140FC5480 tTargetSize = pSizer->GetSize();
            for (unsigned int i = 0; i < 2; ++i)
            {
                if ((float)pNewDesc->aSize[i] != (&tTargetSize.fX)[i])
                    return false;
            }
        }
    }

    pDesc = pNewDesc;
    tView38 = pNewDesc->tArray38.GetView();
    pOtherSize = pNewDesc->aOtherSize;
    tView50 = pNewDesc->tArrayC0.GetView();
    return true;
}
