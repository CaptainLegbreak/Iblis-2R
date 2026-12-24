// Calls the converter with the arguments reordered and returns the value it wrote, or -1 when it failed
// with anything other than error 22.
int sub_0000000140D23CD0(unsigned long long nInput, void* pSource, int nFirst, int nSecond, unsigned int* pResult);   // 0x0000000140D23CD0

// 0x0000000140D4E530
long long sub_0000000140D4E530(void* pSource, int nFirst, int nSecond, unsigned long long nInput)
{
    unsigned int nValue;
    int nResult = sub_0000000140D23CD0(nInput, pSource, nFirst, nSecond, &nValue);
    if (nResult != 0 && nResult != 22)
        return -1;
    return nValue;
}
