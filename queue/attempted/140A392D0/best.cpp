struct Rect_140A392D0
{
    unsigned int nX;        // 0x00
    unsigned int nY;        // 0x04
    unsigned int nZ;        // 0x08
};

struct Holder_140A392D0
{
    char aUnk00[0x8];
    void* pHandle;          // 0x08
};

struct Target_140A392D0
{
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15(void* pSource, unsigned int nY, void* pDest, unsigned long long nX, unsigned long long nZ);
};

struct Context_140A392D0
{
    char aUnk00[0x30];
    Target_140A392D0* pTarget;  // 0x30
    char aUnk38[0x8];
    void* pPending;             // 0x40
};

void sub_0000000140A38BA0(Context_140A392D0* pContext, Holder_140A392D0* pDest, Holder_140A392D0* pSource, const Rect_140A392D0* pRect);   // 0x0000000140A38BA0

// Flushes any pending work, then forwards the copy to the target's slot 15.
// 0x0000000140A392D0
void sub_0000000140A392D0(Context_140A392D0* pContext, Holder_140A392D0* pDest, Holder_140A392D0* pSource, const Rect_140A392D0* pRect)
{
    if (pContext->pPending)
    {
        sub_0000000140A38BA0(pContext, pDest, pSource, pRect);
    }
    pContext->pTarget->Slot15(pSource->pHandle, pRect->nY, pDest->pHandle, pRect->nX, pRect->nZ);
}
