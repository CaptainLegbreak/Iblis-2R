struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0

struct Range_00000001409EFB30 { const char* pData; unsigned long long nSize; };
struct Inner_00000001409EFB30 { void* pFirst; Range_00000001409EFB30* pRange; };
struct Ref_00000001409EFB30 { Inner_00000001409EFB30* pInner; void* pSecond; };

class Object_00000001409EFB30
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
    virtual Ref_00000001409EFB30* GetRef(Ref_00000001409EFB30* pOut);   // vtable slot 18
};

// 0x00000001409EFB30
void* sub_00000001409EFB30(Object_00000001409EFB30* pObject, void* pOut)
{
    Ref_00000001409EFB30 tRef;
    Range_00000001409EFB30* pRange = pObject->GetRef(&tRef)->pInner->pRange;
    sub_000000014005CDB0((String_1400357E0*)pOut, (const char*)pRange->pData, pRange->nSize);
    return pOut;
}
