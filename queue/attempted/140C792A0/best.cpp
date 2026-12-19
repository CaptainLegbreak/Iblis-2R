struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
struct String_140035890;
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0

struct String_140035890
{
    char* pData;                                     // 0x00
    unsigned long long nSize;                        // 0x08
    unsigned long long nCapacity;                    // 0x10
    char aBuffer[16];                                // 0x18

    String_140035890()
    {
        pData = aBuffer;
        nSize = 0;
        nCapacity = 0x800000000000000F;
        aBuffer[0] = 0;
    }

    String_140035890(const char* pText, unsigned long long nLength)
    {
        sub_000000014005CDA0(this, pText, nLength);
    }

    String_140035890(const String_140035890& tOther)
    {
        sub_000000014005CDA0(this, tOther.pData, tOther.nSize);
    }

    ~String_140035890()
    {
        if (!(nCapacity & 0x8000000000000000))
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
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

    String_140035890 substr(unsigned long long nOffset, unsigned long long nCount = (unsigned long long)-1) const
    {
        unsigned long long nRemaining = nSize - nOffset;
        return String_140035890(pData + nOffset, nCount < nRemaining ? nCount : nRemaining);
    }
};

extern const char g_00000001415F6C40[];   // 0x00000001415F6C40

struct MessageLite_140C792A0
{
    virtual ~MessageLite_140C792A0();
    virtual String_140035890 GetTypeName() const;

    bool AppendToString(String_140035890* pOutput) const;   // 0x0000000140A7E1B0

    String_140035890 SerializeAsString() const
    {
        String_140035890 tOutput;
        if (!AppendToString(&tOutput))
        {
            tOutput.clear();
        }
        return tOutput;
    }
};

struct Sender_140C792A0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Send(const char* szPackage, const char* szName, const char* pData, unsigned long long nSize);

    void SendMessage(const MessageLite_140C792A0& tMessage);
};

// Splits the message's type name at its last dot into package and name, then sends its serialized bytes.
// 0x0000000140C792A0
void Sender_140C792A0::SendMessage(const MessageLite_140C792A0& tMessage)
{
    String_140035890 tTypeName = tMessage.GetTypeName();
    unsigned long long nDot = tTypeName.rfind('.');
    String_140035890 tPackage = nDot != (unsigned long long)-1 ? tTypeName.substr(0, nDot) : String_140035890(g_00000001415F6C40, 0);
    String_140035890 tName = nDot != (unsigned long long)-1 ? tTypeName.substr(nDot + 1) : tTypeName;
    String_140035890 tData = tMessage.SerializeAsString();
    Send(tPackage.pData, tName.pData, tData.pData, tData.nSize);
}
