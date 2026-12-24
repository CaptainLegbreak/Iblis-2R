struct Shared_00000001405A5060
{
    virtual void Destroy(int nFlags);
    long volatile nRefs;   // 0x08
};

class RefObject_000000014152BD40;
extern RefObject_000000014152BD40* g_0000000141D3BC30;   // 0x0000000141D3BC30

struct StringData_14078B910 : Shared_00000001405A5060
{
    int nLength;          // 0x10: length in the low 30 bits, a negative value keeps the text on the heap
    wchar_t* pHeap;       // 0x18
    wchar_t aInline[4];   // 0x20

    wchar_t* GetText()
    {
        return nLength >= 0 ? aInline : pHeap;
    }
};

struct SharedRef_00000001405A5060
{
    StringData_14078B910* pShared;

    wchar_t* GetText()
    {
        return pShared ? pShared->GetText() : nullptr;
    }
};

void sub_00000001405AD780(SharedRef_00000001405A5060* pRef, Shared_00000001405A5060* pShared);   // 0x00000001405AD780

// Empties the string: in place when nobody else shares it, otherwise by sharing the empty string.
// 0x000000014078B910
void sub_000000014078B910(SharedRef_00000001405A5060* pString)
{
    wchar_t* szText = pString->GetText();
    if (!szText || !*szText)
        return;
    if (pString->pShared->nRefs == 1)
    {
        *pString->GetText() = 0;
        StringData_14078B910* pData = pString->pShared;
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
        sub_00000001405AD780(pString, (Shared_00000001405A5060*)g_0000000141D3BC30);
    }
}
