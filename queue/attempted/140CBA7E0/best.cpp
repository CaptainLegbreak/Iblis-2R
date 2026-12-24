struct String_14005CEA0
{
    char* pData;                                // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;
};

void sub_000000014005CEA0(String_14005CEA0* pString, unsigned long long nRequired);   // 0x000000014005CEA0

struct StreamBuffer_140CBA7E0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual int Underflow();
    virtual int Uflow();

    unsigned char* pBegin;                  // 0x08
    unsigned char* pNext;                   // 0x10
    unsigned char* pEnd;                    // 0x18

    int GetC()
    {
        if (pNext == pEnd)
            return Underflow();
        return *pNext;
    }

    int BumpC()
    {
        return pNext == pEnd ? Uflow() : *pNext++;
    }

    int NextC()
    {
        if (BumpC() == -1)
            return -1;
        return GetC();
    }
};

struct StreamBase_140CBA7E0
{
    void* pVtbl;                            // 0x00
    StreamBuffer_140CBA7E0* pBuffer;        // 0x08
    int nState;                             // 0x10

    void SetState(int nBits)
    {
        nState |= nBits;
        if (!pBuffer)
            nState |= 1;
    }
};

struct Stream_140CBA7E0
{
    const int* pVbTable;                    // 0x00

    StreamBase_140CBA7E0* Base()
    {
        return (StreamBase_140CBA7E0*)((char*)this + *(const int*)((const char*)pVbTable + 4));
    }
};

// Reads characters up to the next newline (which is consumed but not stored) into the string.
// 0x0000000140CBA7E0
Stream_140CBA7E0* sub_0000000140CBA7E0(Stream_140CBA7E0* pStream, String_14005CEA0* pString)
{
    bool bAny = false;
    if (pStream->Base()->nState)
        pStream->Base()->SetState(4);
    if (!pStream->Base()->nState)
    {
        if (pString->nSize > 0)
        {
            pString->pData[0] = 0;
            pString->nSize = 0;
        }
        for (int c = pStream->Base()->pBuffer->GetC(); ; )
        {
            if (c == -1)
            {
                pStream->Base()->SetState(2);
                break;
            }
            if ((char)c == '\n')
            {
                pStream->Base()->pBuffer->BumpC();
                return pStream;
            }
            unsigned long long nSize = pString->nSize + 1;
            bAny = true;
            sub_000000014005CEA0(pString, nSize);
            pString->pData[pString->nSize] = (char)c;
            pString->pData[nSize] = 0;
            pString->nSize = nSize;
            c = pStream->Base()->pBuffer->NextC();
        }
    }
    if (!bAny)
        pStream->Base()->SetState(4);
    return pStream;
}
