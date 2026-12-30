
extern "C" unsigned long long strlen(const char*);
#pragma intrinsic(strlen)
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
unsigned long long sub_00000001414F1B28(const char* pString, unsigned long long nMaximum);   // 0x00000001414F1B28
struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0
// A string with a buffer of its own; the top bit of the capacity means that the storage is not owned.
struct String_1400357E0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aBuffer[16];                       // 0x18

    __forceinline String_1400357E0(const char* pText) { sub_000000014005CDB0(this, pText, Length(pText)); }
    __forceinline ~String_1400357E0()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            char* const pOld = pData;
            sub_0000000140B3AC60()->Free(pOld);
        }
    }
    static __forceinline unsigned long long Length(const char* p)
    {
        return *p ? strlen(p) : 0;
    }
};
struct Check_140CC72C0
{
    virtual void Destroy(int nFlags);
    virtual bool Test(const String_1400357E0& tText);   // +0x08
};
union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
    Check_140CC72C0* Get() { return bHeap ? reinterpret_cast<Check_140CC72C0*>(nValue & ~1ull) : reinterpret_cast<Check_140CC72C0*>(this); }
};
void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70
struct Validators_1402DABE0
{
    Tagged14005F1C0 tFirst;                 // 0x00
    char unk0x08[0x90];

    // The link found that the constructor only ever builds the one static object, and dropped its argument.
    __forceinline Validators_1402DABE0() { sub_00000001402DABE0(); }
    static void sub_00000001402DABE0();   // 0x00000001402DABE0
    __forceinline ~Validators_1402DABE0()
    {
        Check_140CC72C0* pFirst;
        if (tFirst.nValue & 1)
        {
            pFirst = reinterpret_cast<Check_140CC72C0*>(tFirst.nValue & ~1ull);
            if (pFirst != nullptr)
                goto destroy;
            return;
        }
        pFirst = reinterpret_cast<Check_140CC72C0*>(&tFirst);
    destroy:
        pFirst->Destroy(0);
        sub_000000014005EF70(&tFirst);
    }
};
// The checks of names, made on first use.
inline Validators_1402DABE0& GetValidators()
{
    static Validators_1402DABE0 s_tValidators;
    return s_tValidators;
}
inline bool IsValidName(const char* szName)
{
    String_1400357E0 tName(szName);
    return GetValidators().tFirst.Get()->Test(tName);
}

// Is this a name that a guild or a character can have: at most 60 bytes, with letters of one script?
// 0x000000014047D950
bool sub_000000014047D950(const char* szName)
{
    return sub_00000001414F1B28(szName, 61) < 61 && IsValidName(szName);
}
