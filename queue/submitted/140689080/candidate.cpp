struct Size_0000000140689080
{
    int nWidth;
    int nHeight;
    Size_0000000140689080() {}
};

struct Target_0000000140CFA0E0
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
    virtual Size_0000000140689080 GetSize();
};

struct Component_0000000140CFA0E0
{
    char pad000[0x5C8];
    bool b5C8;
    float f5CC;
};

void sub_0000000140688CF0(Component_0000000140CFA0E0* pComponent, float fValue, bool bFlag);   // 0x0000000140688CF0
Target_0000000140CFA0E0* sub_0000000140689120(Component_0000000140CFA0E0* pComponent);   // 0x0000000140689120

template <typename T>
inline const T& Clamp_0000000140689080(const T& v, const T& lo, const T& hi)
{
    return (v < lo) ? lo : (hi < v) ? hi : v;
}

// 0x0000000140689080
void sub_0000000140689080(Component_0000000140CFA0E0* pComponent, float fDelta)
{
    Target_0000000140CFA0E0* pTarget = sub_0000000140689120(pComponent);
    if (!pTarget)
        return;

    Size_0000000140689080 tSize = pTarget->GetSize();
    int nDim = pComponent->b5C8 ? tSize.nWidth : tSize.nHeight;
    float fValue = pComponent->f5CC + fDelta / static_cast<float>(nDim);
    sub_0000000140688CF0(pComponent, Clamp_0000000140689080(fValue, 0.0f, 1.0f), true);
}
