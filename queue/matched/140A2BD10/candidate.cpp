struct D2BoundingBoxStrc
{
    int nLeft;                              // 0x00
    int nTop;                               // 0x04
    int nRight;                             // 0x08
    int nBottom;                            // 0x0C
};

struct IRenderer
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void SetRect(int nLeft, int nTop, int nRight, int nBottom);
};

struct IRectListener
{
    virtual void OnRect(const D2BoundingBoxStrc& rect) = 0;
};

struct View_140A2BD10;

// The view's listener member: it finds the view that holds it from its own address.
struct ViewRectSink : IRectListener
{
    void OnRect(const D2BoundingBoxStrc& rect) override;
};

struct View_140A2BD10
{
    virtual void Slot0();
    char pad08[0x20 - 0x08];
    ViewRectSink sink;                      // 0x20
    char pad28[0x30 - 0x28];
    IRenderer* pRenderer;                   // 0x30
};

void sub_0000000140A38590(View_140A2BD10* pView);   // 0x0000000140A38590

// 0x0000000140A2BD10
void ViewRectSink::OnRect(const D2BoundingBoxStrc& rect)
{
    View_140A2BD10* pView = reinterpret_cast<View_140A2BD10*>(reinterpret_cast<char*>(this) - 0x20);
    sub_0000000140A38590(pView);
    pView->pRenderer->SetRect(rect.nLeft, rect.nTop, rect.nRight, rect.nBottom);
}
