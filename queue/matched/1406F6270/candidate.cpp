// iblis: std:c++17
extern "C" long _InterlockedExchangeAdd(long volatile* pValue, long nAdd);
#pragma intrinsic(_InterlockedExchangeAdd)
struct IAllocator_14053D7B0;
struct Object1_1406F6270
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
};
struct Object2_1406F6270
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4(long long);
};
IAllocator_14053D7B0* sub_00000001406DC3E0();   // 0x00000001406DC3E0

// Lifted from the image's own code with Ghidra's decompiler, its shape then found by search: names and types are inferred.
// 0x00000001406F6270
void sub_00000001406F6270(long long *pObject, long long nArg2, long long nArg3, long long nArg4)
{
    int *pValue1;
    int nValue1;
    long long nValue2;
    long long *pValue2;
    long long pValue3;

    pValue3 = *pObject;
    if (pValue3 != 0)
    {
        nValue2 = pObject[1];
        if (pValue3 != nValue2)
        {
            do
            {
                pValue2 = *(long long **)(pValue3 + 0x50);
                if (pValue2 != nullptr)
                {
                    pValue1 = (int *)((long long)pValue2 + 0xc);
                    nValue1 = _InterlockedExchangeAdd((volatile long *)pValue1, -1);
                    if (nValue1 == 1)
                    {
                        ((Object1_1406F6270 *)pValue2)->Slot3();
                    }
                }
                pValue3 = pValue3 + 0x60;
            }
            while (pValue3 != nValue2);
            pValue3 = *pObject;
            if (pValue3 == 0)
                goto Label_1406F62EB;
        }
        pValue2 = (long long *)sub_00000001406DC3E0();
        ((Object2_1406F6270 *)pValue2)->Slot4(pValue3);
    }
Label_1406F62EB:
    *pObject = nArg2;
    pObject[1] = nArg3 * 0x60 + nArg2;
    pObject[2] = nArg4 * 0x60 + nArg2;
}
