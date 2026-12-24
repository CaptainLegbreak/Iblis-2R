// If the object is present, asks it for a value for the flag and passes that, with the object's +0x18 field, the
// second flag and the count, on to 0x140246CA0; a missing object gives 0.
struct Source_000000014028CD30
{
    virtual int GetValue(unsigned char nFlag) = 0;
    char pad08[0x18 - 0x08];
    void* p18;                      // 0x18
};

int sub_0000000140246CA0(unsigned char nFlag, void* pFirst, unsigned char nSecondFlag, int nCount, int nValue);   // 0x0000000140246CA0
// iblis: differs the third argument is a flag byte here; 0x14028D1D0 passes a pointer

// 0x000000014028CD30
int sub_000000014028CD30(unsigned char nFlag, int nCount, void* pUnused, int nSecondFlag, Source_000000014028CD30* pSource)
{
    if (!pSource)
        return 0;
    void* pFirst = pSource->p18;
    return sub_0000000140246CA0(nFlag, pFirst, (unsigned char)nSecondFlag, nCount, pSource->GetValue(nFlag));
}
