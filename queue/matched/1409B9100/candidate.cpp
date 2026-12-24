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

struct View_1409B9100;

// The view's listener member: it finds the view that holds it from its own address.
struct ViewRectSink : IRectListener
{
    void OnRect(const D2BoundingBoxStrc& rect) override;
};

struct View_1409B9100
{
    virtual void Slot0();
    char pad08[0x20 - 0x08];
    ViewRectSink sink;                      // 0x20
    char pad28[0x30 - 0x28];
    IRenderer* pRenderer;                   // 0x30
};

void sub_00000001409C58A0(View_1409B9100* pView);   // 0x00000001409C58A0

// 0x00000001409B9100
void ViewRectSink::OnRect(const D2BoundingBoxStrc& rect)
{
    View_1409B9100* pView = reinterpret_cast<View_1409B9100*>(reinterpret_cast<char*>(this) - 0x20);
    sub_00000001409C58A0(pView);
    pView->pRenderer->SetRect(rect.nLeft, rect.nTop, rect.nRight, rect.nBottom);
}
