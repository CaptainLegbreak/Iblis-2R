// If the object is present, asks it for a value for the flag and passes that, with the object's +0x18 field, the
// second flag and the count, on to 0x14028DCD0; a missing object gives 0.
struct Source_00000001402C1100
{
    virtual int GetValue(unsigned char nFlag) = 0;
    char pad08[0x18 - 0x08];
    void* p18;                      // 0x18
};

int sub_000000014028DCD0(unsigned char nFlag, void* pFirst, unsigned char nSecondFlag, int nCount, int nValue);   // 0x000000014028DCD0
// iblis: differs the third argument is a flag byte here; 0x1402C15A0 passes a pointer

// 0x00000001402C1100
int sub_00000001402C1100(unsigned char nFlag, int nCount, void* pUnused, int nSecondFlag, Source_00000001402C1100* pSource)
{
    if (!pSource)
        return 0;
    void* pFirst = pSource->p18;
    return sub_000000014028DCD0(nFlag, pFirst, (unsigned char)nSecondFlag, nCount, pSource->GetValue(nFlag));
}
