struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0

struct String_1400357E0
{
    char* pData;                                     // 0x00
    unsigned long long nSize;                        // 0x08
    unsigned long long nCapacity;                    // 0x10
    char aBuffer[16];                                // 0x18

    String_1400357E0()
    {
        pData = aBuffer;
        nSize = 0;
        nCapacity = 0x800000000000000F;
        aBuffer[0] = 0;
    }

    String_1400357E0(const char* pText, unsigned long long nLength)
    {
        sub_000000014005CDB0(this, pText, nLength);
    }

    String_1400357E0(const String_1400357E0& tOther)
    {
        sub_000000014005CDB0(this, tOther.pData, tOther.nSize);
    }

    ~String_1400357E0()
    {
        if (!(nCapacity & 0x8000000000000000))
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }

    void clear()
    {
        pData[0] = 0;
        nSize = 0;
    }

    unsigned long long rfind(char ch, unsigned long long nOffset = (unsigned long long)-1) const
    {
        unsigned long long nPos = nSize < nOffset ? nSize : nOffset;
        if (nSize)
        {
            if (nPos >= nSize - 1)
            {
                nPos = nSize - 1;
            }
            for (;; --nPos)
            {
                if (pData[nPos] == ch)
                {
                    return nPos;
                }
                if (!nPos)
                {
                    break;
                }
            }
        }
        return (unsigned long long)-1;
    }

    String_1400357E0 substr(unsigned long long nOffset, unsigned long long nCount = (unsigned long long)-1) const
    {
        unsigned long long nRemaining = nSize - nOffset;
        return String_1400357E0(pData + nOffset, nCount < nRemaining ? nCount : nRemaining);
    }
};

extern const char g_0000000141568C30[];   // 0x0000000141568C30

struct MessageLite_140BFDD10
{
    virtual ~MessageLite_140BFDD10();
    virtual String_1400357E0 GetTypeName() const;

    bool AppendToString(String_1400357E0* pOutput) const;   // 0x0000000140A04420

    String_1400357E0 SerializeAsString() const
    {
        String_1400357E0 tOutput;
        if (!AppendToString(&tOutput))
        {
            tOutput.clear();
        }
        return tOutput;
    }
};

struct Sender_140BFDD10
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Send(const char* szPackage, const char* szName, const char* pData, unsigned long long nSize);

    void SendMessage(const MessageLite_140BFDD10& tMessage);
};

// Splits the message's type name at its last dot into package and name, then sends its serialized bytes.
// 0x0000000140BFDD10
void Sender_140BFDD10::SendMessage(const MessageLite_140BFDD10& tMessage)
{
    String_1400357E0 tTypeName = tMessage.GetTypeName();
    unsigned long long nDot = tTypeName.rfind('.');
    String_1400357E0 tPackage = nDot != (unsigned long long)-1 ? tTypeName.substr(0, nDot) : String_1400357E0(g_0000000141568C30, 0);
    String_1400357E0 tName = nDot != (unsigned long long)-1 ? tTypeName.substr(nDot + 1) : tTypeName;
    String_1400357E0 tData = tMessage.SerializeAsString();
    Send(tPackage.pData, tName.pData, tData.pData, tData.nSize);
}
