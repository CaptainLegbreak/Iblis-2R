extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)

struct LogMessage
{
    LogMessage(int nLevel, const char* szFile, int nLine);
    ~LogMessage();
    LogMessage& operator<<(const char* szText);
    char aData[0x30];
};

struct LogFinisher
{
    void operator=(LogMessage& tMessage);
};

// protobuf's release GOOGLE_DCHECK: dead code whose temporaries keep rcx's home slot.
#define GOOGLE_DCHECK(EXPRESSION) \
    while (false) (EXPRESSION) ? (void)0 : LogFinisher() = LogMessage(3, __FILE__, __LINE__) << "CHECK failed: " #EXPRESSION ": "

struct UnknownField
{
    void* p0;
    void* p8;
    void Delete();   // 0x0000000140A7D770
};

struct UnknownFields
{
    UnknownField* pData;        // 0x00
    unsigned long long nSize;   // 0x08
};

struct UnknownFieldSet
{
    UnknownFields* pFields;

    void ClearFallback()
    {
        GOOGLE_DCHECK(pFields != 0);
        for (int i = 0; i < pFields->nSize; i++)
            pFields->pData[i].Delete();
        pFields->nSize = 0;
    }

    void Clear()
    {
        if (pFields != 0)
            ClearFallback();
    }
};

struct Message_141179810
{
    void Clear();   // 0x0000000141179810
};

struct Deletable_3
{
    virtual void Destroy(int nFlags);
};

struct Deletable_4
{
    virtual void Destroy(int nFlags);
};

struct Deletable_5
{
    virtual void Destroy(int nFlags);
};

struct Deletable_6
{
    virtual void Destroy(int nFlags);
};

struct Deletable_7
{
    virtual void Destroy(int nFlags);
};

struct Deletable_8
{
    virtual void Destroy(int nFlags);
};

struct Message_141291390
{
    void* pVtbl;
    UnknownFieldSet tUnknown;
    unsigned int aHasBits[1];
    int nCachedSize;
    Message_141179810* pChild;
    bool bFlag;
    union
    {
        Deletable_3* pValue3;
        Deletable_4* pValue4;
        Deletable_5* pValue5;
        Deletable_6* pValue6;
        Deletable_7* pValue7;
        Deletable_8* pValue8;
    };
    int nKind;

    bool HasBit(int nBit) const
    {
        return (aHasBits[0] >> nBit) & 1;
    }

    void Clear();
};

// 0x0000000141291390
void Message_141291390::Clear()
{
    if (aHasBits[0] & 3)
    {
        if (HasBit(0) && pChild)
            pChild->Clear();
        bFlag = false;
    }
    switch (nKind)
    {
    case 3:
        if (pValue3)
            pValue3->Destroy(1);
        break;
    case 4:
        if (pValue4)
            pValue4->Destroy(1);
        break;
    case 5:
        if (pValue5)
            pValue5->Destroy(1);
        break;
    case 6:
        if (pValue6)
            pValue6->Destroy(1);
        break;
    case 7:
        if (pValue7)
            pValue7->Destroy(1);
        break;
    case 8:
        if (pValue8)
            pValue8->Destroy(1);
        break;
    }
    nKind = 0;
    memset(aHasBits, 0, sizeof(aHasBits));
    tUnknown.Clear();
}
