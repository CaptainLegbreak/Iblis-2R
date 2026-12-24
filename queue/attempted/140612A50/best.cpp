extern "C" int __cdecl memcmp(const void* pLeft, const void* pRight, unsigned long long nSize);

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

void sub_00000001400648B0(void* pString, const char* pText, unsigned long long nLength);   // 0x00000001400648B0

struct View_140479150
{
    const char* pData;
    unsigned long long nSize;
};
unsigned long long sub_0000000140479150(View_140479150 tText);   // 0x0000000140479150

struct String_1400357E0
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10  top bit: pData is the local buffer
    char aBuffer[16];               // 0x18

    ~String_1400357E0()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            void* p = pData;
            sub_0000000140B3AC60()->Free(p);
        }
    }
};

inline int CompareText(const char* pLeft, unsigned long long nLeft, const char* pRight, unsigned long long nRight)
{
    unsigned long long nCompare = nLeft;
    if (nRight < nLeft)
        nCompare = nRight;
    if (nCompare)
    {
        int nResult = memcmp(pLeft, pRight, nCompare);
        if (nResult)
            return nResult;
    }
    return (int)(nLeft - nRight);
}

template <class S> inline bool SetText(S* pText, const char* pData, unsigned long long nSize)
{
    if (CompareText(pText->pData, pText->nSize, pData, nSize) == 0)
        return false;
    sub_00000001400648B0(pText, pData, nSize);
    return true;
}
template <class S> inline bool SetText(S* pText, const View_140479150& t)
{
    if (CompareText(pText->pData, pText->nSize, t.pData, t.nSize) == 0)
        return false;
    sub_00000001400648B0(pText, t.pData, t.nSize);
    return true;
}

template <class T>
inline const T& Min_140612A50(const T& a, const T& b)
{
    return b < a ? b : a;
}

// A text widget.
class Label_140612A50
{
public:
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
    virtual void Slot0A();
    virtual void Slot0B();
    virtual void Slot0C();
    virtual void Slot0D();
    virtual void Slot0E();
    virtual void Slot0F();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual String_1400357E0* GetText(String_1400357E0* pOut);   // 0xC0
    virtual void Refresh();                                       // 0xC8

    char pad08[0x558 - 8];
    String_1400357E0 tText;                 // 0x558
    unsigned long long nMaxWidth;           // 0x580

    void sub_0000000140612A50(const View_140479150* pText);
};

// Sets the label's text when it changed, refreshes it, and caps the width to that of the new text.
// Inferred: the parameter goes to its uses through a small class with a constructor. That leaves its argument slot free, and the
// image saves a register there.
template<class T>
struct ParamHold
{
    T v;

    ParamHold(T p) : v(p) {}
};

__forceinline void SetLabelText(Label_140612A50* pLabel, const View_140479150* P)
{
    if (CompareText(pLabel->tText.pData, pLabel->tText.nSize, P->pData, P->nSize) == 0)
        return;
    sub_00000001400648B0(&pLabel->tText, P->pData, P->nSize);
    pLabel->Refresh();
}

// 0x0000000140612A50
void Label_140612A50::sub_0000000140612A50(const View_140479150* pText)
{
    ParamHold<const View_140479150*> t_pText(pText);
    SetLabelText(this, t_pText.v);
    String_1400357E0 tShown;
    String_1400357E0* pShown = GetText(&tShown);
    View_140479150 tView = { pShown->pData, pShown->nSize };
    unsigned long long nWidth = sub_0000000140479150(tView);
    nMaxWidth = Min_140612A50(nMaxWidth, nWidth);
}
