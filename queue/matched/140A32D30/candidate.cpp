// Copies a box (a 4-float rectangle and a 2-float extent) to a local and passes it to virtual slot 21 of the target at +0x10.
struct Rect140A32D30 { float aValues[4]; };

struct Box140A32D30
{
    Rect140A32D30 rect;    // 0x00
    float fX;         // 0x10
    float fY;         // 0x14
};

struct Target140A32D30
{
    virtual void Slot00(); virtual void Slot01(); virtual void Slot02(); virtual void Slot03();
    virtual void Slot04(); virtual void Slot05(); virtual void Slot06(); virtual void Slot07();
    virtual void Slot08(); virtual void Slot09(); virtual void Slot10(); virtual void Slot11();
    virtual void Slot12(); virtual void Slot13(); virtual void Slot14(); virtual void Slot15();
    virtual void Slot16(); virtual void Slot17(); virtual void Slot18(); virtual void Slot19();
    virtual void Slot20();
    virtual void SetBox(int nMode, Box140A32D30* pBox);   // 0xA8
};

struct Owner140A32D30
{
    char unk0x00[0x10];
    Target140A32D30* pTarget;   // 0x10
};

// 0x0000000140A32D30
void sub_0000000140A32D30(Owner140A32D30* pThis, const Box140A32D30* pBox)
{
    Box140A32D30 box;
    box.rect = pBox->rect;
    box.fY = pBox->fY;
    box.fX = pBox->fX;
    pThis->pTarget->SetBox(1, &box);
}
