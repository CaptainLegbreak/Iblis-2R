// 0.0
// iblis: std:c++17
struct IAllocator_415AEB00;
struct sub_000000014098C480Strc;
struct Object1_14098D420
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4(long long **);
};
struct Object2_14098D420
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4(long long *);
};
IAllocator_415AEB00 * sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
void sub_000000014098C480(sub_000000014098C480Strc *);   // 0x000000014098C480

// Lifted from the image's own code with Ghidra's decompiler, its shape then found by search: names and types are inferred.
// 0x000000014098D420
long long sub_000000014098D420(long long pObject)
{
    long long pValue1;
    long long *pValue2;
    long long **pValue3;
    long long **pValue4;
    unsigned long long nValue1;
    long long *pValue5;
    long long nValue2;

    nValue1 = *(unsigned long long *)(pObject + 0x48);
    if (nValue1 != 0 && *(unsigned long long *)(pObject + 0x20) >= *(long long *)(pObject + 0x50) + nValue1)
    {
        nValue2 = 0;
        if (*(unsigned long long *)(pObject + 0x20) > nValue1)
        {
            while (*(unsigned long long *)(pObject + 0x20) > *(unsigned long long *)(pObject + 0x48))
            {
                pValue1 = *(long long *)(pObject + 0x18);
                if (pValue1 != 0)
                {
                    pValue2 = *(long long **)(*(long long *)(pObject + 0x30) + 0x10);
                    nValue1 = (((unsigned long long)pValue2 >> 0x21) ^ (unsigned long long)pValue2) * -0xae502812aa7333ll;
                    nValue1 = ((nValue1 >> 0x21) ^ nValue1) * -0x3b314601e57a13adll;
                    nValue1 = ((nValue1 >> 0x21) ^ nValue1) & (*(long long *)(pObject + 0x10) - 1U);
                    pValue3 = *(long long ***)(pValue1 + nValue1 * 8);
                    pValue4 = (long long **)(pValue1 + nValue1 * 8);
                    while (pValue3 != nullptr && pValue2 != pValue3[1])
                    {
                        pValue4 = pValue3;
                        pValue3 = (long long **)(*pValue3);
                    }
                    pValue3 = (long long **)(*pValue4);
                    if (pValue3 != nullptr)
                    {
                        pValue2 = *pValue3;
                        pValue5 = (long long *)sub_0000000140BB4BD0();
                        ((Object1_14098D420 *)pValue5)->Slot4(pValue3);
                        *pValue4 = pValue2;
                        *(long long *)(pObject + 0x20) = *(long long *)(pObject + 0x20) + -1;
                    }
                }
                pValue2 = *(long long **)(pObject + 0x30);
                *(long long *)(*pValue2 + 8) = pValue2[1];
                *((long long *)pValue2[1]) = *pValue2;
                if ((void *)pValue2[3] != nullptr)
                {
                    sub_000000014098C480((sub_000000014098C480Strc *)((void *)pValue2[3]));
                }
                pValue5 = (long long *)sub_0000000140BB4BD0();
                ((Object2_14098D420 *)pValue5)->Slot4(pValue2);
                *(long long *)(pObject + 0x40) = *(long long *)(pObject + 0x40) + -1;
                nValue2 = nValue2 + 1;
            }
        }
        return nValue2;
    }
    return 0;
}
