extern "C" float __cdecl roundf(float fValue);

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

template <class T, unsigned long long N>
struct SmallVector
{
    static const unsigned long long INLINE_FLAG = 0x8000000000000000;

    T* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;   // top bit: pData is the inline buffer
    T aInline[N];

    SmallVector() : pData(aInline), nSize(0), nCapacity(INLINE_FLAG | N) {}

    ~SmallVector()
    {
        if (!(nCapacity & INLINE_FLAG))
        {
            sub_0000000140B3AC60()->Free(pData);
        }
    }

    T* begin() { return pData; }
    T* end() { return pData + nSize; }

    void Grow(unsigned long long nRequired)
    {
        unsigned long long nOldCapacity = nCapacity & ~INLINE_FLAG;
        if (nRequired > nOldCapacity)
        {
            unsigned long long nGrowth = (nCapacity >> 1) & 0x3FFFFFFFFFFFFFFF;
            unsigned long long nNewCapacity = nOldCapacity + (nOldCapacity + nGrowth >= nRequired ? nGrowth : 1);
            nCapacity ^= (nNewCapacity ^ nCapacity) & ~INLINE_FLAG;
            T* pNew = (T*)sub_0000000140B3AC60()->Allocate(nNewCapacity * sizeof(T), 16);
            T* pOut = pNew;
            for (T* p = pData; p != pData + nSize; ++p)
            {
                *pOut++ = *p;
            }
            if (!(nCapacity & INLINE_FLAG))
            {
                sub_0000000140B3AC60()->Free(pData);
            }
            nCapacity &= ~INLINE_FLAG;
            pData = pNew;
        }
    }

    void push_back(const T& tValue)
    {
        unsigned long long nIndex = &tValue - pData;
        if (nSize == (nCapacity & ~INLINE_FLAG))
        {
            Grow(nSize + 1);
        }
        if (nIndex < nSize)
        {
            pData[nSize] = pData[nIndex];
        }
        else
        {
            pData[nSize] = tValue;
        }
        ++nSize;
    }
};

struct D2UIPointStrc
{
    int nX;                                            // +0x00
    int nY;                                            // +0x04

    D2UIPointStrc() = default;
    D2UIPointStrc(int nNewX, int nNewY) : nX(nNewX), nY(nNewY) {}
};

struct D2UIRectStrc
{
    D2UIPointStrc tPosition;                           // +0x00
    D2UIPointStrc tSize;                               // +0x08

    D2UIRectStrc() = default;
    D2UIRectStrc(int nX, int nY, int nWidth, int nHeight) : tPosition(nX, nY), tSize(nWidth, nHeight) {}
};

struct D2UIWidgetStrc
{
    char _unk0x00[0x30];
    D2UIWidgetStrc* pParent;                           // +0x30
    char _unk0x38[0x10];
    float fAnchorX;                                    // +0x48
    float fAnchorY;                                    // +0x4C
    char _unk0x50[0x2];
    bool bFitToParent;                                 // +0x52
    char _unk0x53[0x1D];
    D2UIRectStrc tRect;                                // +0x70
    float fScale;                                      // +0x80

    D2UIRectStrc GetRect() const;   // 0x00000001405F8000
    void SetPositionFromScreen(const D2UIPointStrc* pScreen);

    D2UIRectStrc GetRectInline() const
    {
        if (bFitToParent)
        {
            const D2UIRectStrc tParentRect = pParent->GetRect();
            return D2UIRectStrc(0, 0, tParentRect.tSize.nX, tParentRect.tSize.nY);
        }
        return tRect;
    }
};

// Places the widget so that it sits at a screen point, undoing each ancestor's scale, anchor and position.
// 0x00000001405F84D0
void D2UIWidgetStrc::SetPositionFromScreen(const D2UIPointStrc* pScreen)
{
    SmallVector<D2UIWidgetStrc*, 32> tChain;
    for (D2UIWidgetStrc* pWidget = this; pWidget; pWidget = pWidget->pParent)
    {
        tChain.push_back(pWidget);
    }

    float fX = (float)pScreen->nX;
    float fY = (float)pScreen->nY;
    for (D2UIWidgetStrc** ppWidget = tChain.end(); ppWidget != tChain.begin();)
    {
        D2UIWidgetStrc* pWidget = *--ppWidget;
        D2UIWidgetStrc* pParent = pWidget->pParent;
        if (pParent)
        {
            fX /= pParent->fScale;
            fY /= pParent->fScale;
            const D2UIRectStrc tParentRect = pParent->GetRectInline();
            fX -= tParentRect.tSize.nX * pWidget->fAnchorX;
            fY -= tParentRect.tSize.nY * pWidget->fAnchorY;
        }
        if (pWidget != this)
        {
            const D2UIRectStrc tRect = pWidget->GetRectInline();
            fX -= tRect.tPosition.nX;
            fY -= tRect.tPosition.nY;
        }
    }

    tRect.tPosition.nX = (int)roundf(fX);
    tRect.tPosition.nY = (int)roundf(fY);
}
