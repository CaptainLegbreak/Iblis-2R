struct Shared_0000000140614050
{
    virtual void Destroy(int nFlags);
    long volatile nRefs;   // 0x08
};

class RefObject_00000001415BA4E0;
extern RefObject_00000001415BA4E0* g_0000000141E2AEE0;   // 0x0000000141E2AEE0

struct StringData_1407FCA30 : Shared_0000000140614050
{
    int nLength;          // 0x10: length in the low 30 bits, a negative value keeps the text on the heap
    wchar_t* pHeap;       // 0x18
    wchar_t aInline[4];   // 0x20

    wchar_t* GetText()
    {
        return nLength >= 0 ? aInline : pHeap;
    }
};

struct SharedRef_0000000140614050
{
    StringData_1407FCA30* pShared;

    wchar_t* GetText()
    {
        return pShared ? pShared->GetText() : nullptr;
    }
};

void sub_000000014061D0E0(SharedRef_0000000140614050* pRef, Shared_0000000140614050* pShared);   // 0x000000014061D0E0

// Empties the string: in place when nobody else shares it, otherwise by sharing the empty string.
// 0x00000001407FCA30
void sub_00000001407FCA30(SharedRef_0000000140614050* pString)
{
    wchar_t* szText = pString->GetText();
    if (!szText || !*szText)
        return;
    if (pString->pShared->nRefs == 1)
    {
        *pString->GetText() = 0;
        StringData_1407FCA30* pData = pString->pShared;
        wchar_t* pText = pData->GetText();
        unsigned int nLength = pData->nLength & 0x3FFFFFFF;
        while ((int)nLength > 1)
        {
            --nLength;
            pText[nLength] = 0;
        }
        pData->nLength &= 0xC0000000;
    }
    else
    {
        sub_000000014061D0E0(pString, (Shared_0000000140614050*)g_0000000141E2AEE0);
    }
}
