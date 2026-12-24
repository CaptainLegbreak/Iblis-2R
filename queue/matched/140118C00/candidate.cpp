// Swaps two optional strings: both set swaps the strings, one set moves its string over and empties itself.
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

// String with a 16-byte inline buffer; the capacity's top bit marks storage it does not own.
struct String_140118C00
{
    char* pData;                                // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[16];                           // 0x18

    // The move constructor 0x14005D040, inlined.
    __forceinline String_140118C00(String_140118C00&& other)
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
            sub_000000014005CDB0(reinterpret_cast<String_1400357E0*>(this), other.pData, other.nSize);
        }
    }
    ~String_140118C00()
    {
        if (!bNotOwned)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};

struct String_140079DF0;
void sub_0000000140079DF0(String_140079DF0* self,String_140079DF0* other);   // 0x0000000140079DF0

inline void* operator new(unsigned long long, void* pWhere) noexcept { return pWhere; }

struct Text_140156D70
{
    union
    {
        String_140118C00 tValue;                // 0x00
    };
    bool bOwned;                             // 0x28
    ~Text_140156D70() {}
};

struct Result_140156D70
{
    union
    {
        String_140118C00 tValue;                // 0x00
    };
    bool bOwned;                             // 0x28
    ~Result_140156D70() {}
};

template <class T>
inline void Reset_140118C00(T* pOptional)
{
    if (pOptional->bOwned)
        pOptional->tValue.~String_140118C00();
    pOptional->bOwned = false;
}

// 0x0000000140118C00
void sub_0000000140118C00(Text_140156D70* pText, Result_140156D70* pOut)
{
    if (pText->bOwned)
    {
        if (pOut->bOwned)
        {
            sub_0000000140079DF0(reinterpret_cast<String_140079DF0*>(&pText->tValue), reinterpret_cast<String_140079DF0*>(&pOut->tValue));
            return;
        }
        new (&pOut->tValue) String_140118C00(static_cast<String_140118C00&&>(pText->tValue));
        pOut->bOwned = true;
        Reset_140118C00(pText);
    }
    else if (pOut->bOwned)
    {
        new (&pText->tValue) String_140118C00(static_cast<String_140118C00&&>(pOut->tValue));
        pText->bOwned = true;
        Reset_140118C00(pOut);
    }
}
