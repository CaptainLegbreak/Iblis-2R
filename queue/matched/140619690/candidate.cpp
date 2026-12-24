struct Size_0000000140619690
{
    int nWidth;
    int nHeight;
    Size_0000000140619690() {}
};

struct Target_0000000140C772C0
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
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual Size_0000000140619690 GetSize();
};

struct Component_0000000140C772C0
{
    char pad000[0x5C8];
    bool b5C8;
    float f5CC;
};

void sub_0000000140619300(Component_0000000140C772C0* pComponent, float fValue, bool bFlag);   // 0x0000000140619300
Target_0000000140C772C0* sub_0000000140619730(Component_0000000140C772C0* pComponent);   // 0x0000000140619730

template <typename T>
inline const T& Clamp_0000000140619690(const T& v, const T& lo, const T& hi)
{
    return (v < lo) ? lo : (hi < v) ? hi : v;
}

// 0x0000000140619690
void sub_0000000140619690(Component_0000000140C772C0* pComponent, float fDelta)
{
    Target_0000000140C772C0* pTarget = sub_0000000140619730(pComponent);
    if (!pTarget)
        return;

    Size_0000000140619690 tSize = pTarget->GetSize();
    int nDim = pComponent->b5C8 ? tSize.nWidth : tSize.nHeight;
    float fValue = pComponent->f5CC + fDelta / static_cast<float>(nDim);
    sub_0000000140619300(pComponent, Clamp_0000000140619690(fValue, 0.0f, 1.0f), true);
}
