struct sub_0000000140A764D0_String
{
    unsigned char aUnknown00[8];
    union
    {
        short nFlags;   // bit 0: shared; bits 5-15: the short length, or negative when nLength holds it
        struct
        {
            unsigned char bShared : 1;
        };
    };
    short nUnknown0A;
    int nLength;

    bool IsShared() const
    {
        return bShared != 0;
    }

    int GetLength() const
    {
        return nFlags >= 0 ? nFlags >> 5 : nLength;
    }

    void Release()
    {
        if ((nFlags & 1) != 0)
        {
            nFlags = 2;
        }
    }

    void Clear()
    {
        if (IsShared())
        {
            Release();
        }
        else if (GetLength() != 0)
        {
            nFlags &= 0x1F;
        }
    }
};

struct sub_0000000140A764D0_Owner;

void sub_0000000140A762E0(sub_0000000140A764D0_Owner* pOwner, sub_0000000140A764D0_String* pString, bool bNotify);   // 0x0000000140A762E0

// 0x0000000140A764D0
void sub_0000000140A764D0(void* pListener, sub_0000000140A764D0_String* pString, bool bNotify)
{
    pString->Clear();
    sub_0000000140A762E0(reinterpret_cast<sub_0000000140A764D0_Owner*>(static_cast<char*>(pListener) - 8), pString, bNotify);
}
