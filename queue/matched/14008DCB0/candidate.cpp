// Swaps two optional strings: both set swaps the strings, one set moves its string over and empties itself.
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

// String with a 16-byte inline buffer; the capacity's top bit marks storage it does not own.
struct String_14008DCB0
{
    char* pData;                                // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[16];                           // 0x18

    // The move constructor 0x14005D060, inlined.
    __forceinline String_14008DCB0(String_14008DCB0&& other)
    {
        if (!other.bNotOwned)
        {
            pData = other.pData;
            bNotOwned = 0;
            nSize = other.nSize;
            nCapacity = other.nCapacity;
            other.pData = other.aBuffer;
            other.nSize = 0;
            other.nCapacity = 15;
            other.bNotOwned = 1;
            other.pData[0] = 0;
        }
        else
        {
            sub_000000014005CDA0(reinterpret_cast<String_140035890*>(this), other.pData, other.nSize);
        }
    }
    ~String_14008DCB0()
    {
        if (!bNotOwned)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};

struct String_140088C40;
void sub_0000000140088C40(String_140088C40* self,String_140088C40* other);   // 0x0000000140088C40

inline void* operator new(unsigned long long, void* pWhere) noexcept { return pWhere; }

struct Text_14008DF30
{
    union
    {
        String_14008DCB0 tValue;                // 0x00
    };
    bool bOwned;                             // 0x28
    ~Text_14008DF30() {}
};

struct Result_14008DF30
{
    union
    {
        String_14008DCB0 tValue;                // 0x00
    };
    bool bOwned;                             // 0x28
    ~Result_14008DF30() {}
};

template <class T>
inline void Reset_14008DCB0(T* pOptional)
{
    if (pOptional->bOwned)
        pOptional->tValue.~String_14008DCB0();
    pOptional->bOwned = false;
}

// 0x000000014008DCB0
void sub_000000014008DCB0(Text_14008DF30* pText, Result_14008DF30* pOut)
{
    if (pText->bOwned)
    {
        if (pOut->bOwned)
        {
            sub_0000000140088C40(reinterpret_cast<String_140088C40*>(&pText->tValue), reinterpret_cast<String_140088C40*>(&pOut->tValue));
            return;
        }
        new (&pOut->tValue) String_14008DCB0(static_cast<String_14008DCB0&&>(pText->tValue));
        pOut->bOwned = true;
        Reset_14008DCB0(pText);
    }
    else if (pOut->bOwned)
    {
        new (&pText->tValue) String_14008DCB0(static_cast<String_14008DCB0&&>(pOut->tValue));
        pText->bOwned = true;
        Reset_14008DCB0(pOut);
    }
}
