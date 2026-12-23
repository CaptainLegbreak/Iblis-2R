struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Optional_1407B91B0
{
    void* pData;
    long long nSize;
    long long nCapacity;
    char aStorage[56];
    bool bSet;
};
Optional_1407B91B0* sub_00000001407B91B0_Assign(Optional_1407B91B0* pDest, const Optional_1407B91B0* pSrc);   // 0x00000001407B91B0

struct String_140035890 {char* pData;unsigned long long nSize;unsigned long long nCapacity:63;unsigned long long bNotOwned:1;};
struct String_14008D9D0:String_140035890 {char local[16];};
String_14008D9D0* sub_000000014008D9D0(String_14008D9D0* p,String_140035890* q);   // 0x000000014008D9D0

// A string with a 256-character local buffer.
struct LongString_14008DFC0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10  negative: pData is the local buffer
    char aBuffer[0x100];                    // 0x18
};
struct OptionalString_14008DFC0
{
    LongString_14008DFC0 tValue;            // 0x00
    bool bHasValue;                         // 0x118

    __forceinline OptionalString_14008DFC0(OptionalString_14008DFC0&& tOther) : bHasValue(tOther.bHasValue)
    {
        if (bHasValue)
            sub_000000014008D9D0(reinterpret_cast<String_14008D9D0*>(&tValue), reinterpret_cast<String_140035890*>(&tOther.tValue));
    }
    __forceinline ~OptionalString_14008DFC0()
    {
        if (bHasValue && tValue.nCapacity >= 0)
        {
            char* p = tValue.pData;
            sub_0000000140BB4BD0()->Free(p);
        }
    }
    __forceinline OptionalString_14008DFC0& operator=(OptionalString_14008DFC0&& tOther);
};
void sub_000000014008DFC0(OptionalString_14008DFC0* pLeft, OptionalString_14008DFC0* pRight);   // 0x000000014008DFC0

inline OptionalString_14008DFC0& OptionalString_14008DFC0::operator=(OptionalString_14008DFC0&& tOther)
{
    OptionalString_14008DFC0 tTemp(static_cast<OptionalString_14008DFC0&&>(tOther));
    sub_000000014008DFC0(&tTemp, this);
    return *this;
}

// A plain value that may be missing.
template <class T> struct Optional_140C52FB0
{
    T tValue;
    bool bSet;

    __forceinline Optional_140C52FB0(const Optional_140C52FB0& t) : bSet(t.bSet)
    {
        if (bSet)
            tValue = t.tValue;
    }
    __forceinline void Swap(Optional_140C52FB0& t)
    {
        if (bSet && t.bSet)
        {
            const T tOld = tValue;
            tValue = t.tValue;
            t.tValue = tOld;
        }
        else if (bSet)
        {
            t.tValue = tValue;
            t.bSet = true;
            bSet = false;
        }
        else if (t.bSet)
        {
            tValue = t.tValue;
            bSet = true;
            t.bSet = false;
        }
    }
    __forceinline Optional_140C52FB0& operator=(const Optional_140C52FB0& t)
    {
        Optional_140C52FB0 tTemp(t);
        tTemp.Swap(*this);
        return *this;
    }
};

struct Settings_140C52FB0
{
    unsigned long long n00;                 // 0x000
    int n08;                                // 0x008
    Optional_1407B91B0 tFirst;              // 0x010
    Optional_1407B91B0 tSecond;             // 0x068
    unsigned long long nC0;                 // 0x0C0
    int nC8;                                // 0x0C8
    int nCC;                                // 0x0CC
    int nD0;                                // 0x0D0
    Optional_140C52FB0<unsigned long long> tD8;   // 0x0D8
    OptionalString_14008DFC0 tE8;           // 0x0E8
    int n208;                               // 0x208
    int n20C;                               // 0x20C
    Optional_140C52FB0<int> t210;           // 0x210
    bool b218;                              // 0x218

    Settings_140C52FB0& operator=(Settings_140C52FB0&& t);
};

// 0x0000000140C52FB0
Settings_140C52FB0& Settings_140C52FB0::operator=(Settings_140C52FB0&& t)
{
    n00 = t.n00;
    n08 = t.n08;
    sub_00000001407B91B0_Assign(&tFirst, &t.tFirst);
    sub_00000001407B91B0_Assign(&tSecond, &t.tSecond);
    nC0 = t.nC0;
    nC8 = t.nC8;
    nCC = t.nCC;
    nD0 = t.nD0;
    tD8 = t.tD8;
    tE8 = static_cast<OptionalString_14008DFC0&&>(t.tE8);
    n208 = t.n208;
    n20C = t.n20C;
    t210 = t.t210;
    b218 = t.b218;
    return *this;
}
