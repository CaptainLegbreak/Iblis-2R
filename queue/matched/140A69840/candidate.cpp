struct String_140035890;
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0

struct Range_0000000140A69840 { const char* pData; unsigned long long nSize; };
struct Inner_0000000140A69840 { void* pFirst; Range_0000000140A69840* pRange; };
struct Ref_0000000140A69840 { Inner_0000000140A69840* pInner; void* pSecond; };

class Object_0000000140A69840
{
public:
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
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual Ref_0000000140A69840* GetRef(Ref_0000000140A69840* pOut);   // vtable slot 18
};

// 0x0000000140A69840
void* sub_0000000140A69840(Object_0000000140A69840* pObject, void* pOut)
{
    Ref_0000000140A69840 tRef;
    Range_0000000140A69840* pRange = pObject->GetRef(&tRef)->pInner->pRange;
    sub_000000014005CDA0((String_140035890*)pOut, (const char*)pRange->pData, pRange->nSize);
    return pOut;
}
