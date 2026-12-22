// iblis: std:c++17
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
struct D2IntArrayStrc
{
    char unk0x00[0x38];
    int* pValues;                           // 0x38
};

template <typename T>
inline void Swap(T& a, T& b)
{
    T tTemp = a;
    a = b;
    b = tTemp;
}

// 0x0000000140574BA0
void sub_0000000140574BA0(D2IntArrayStrc* pArray, __int64 nFirst, __int64 nSecond)
{
    int* pValues = pArray->pValues;
    int* pSecond = &pValues[nSecond];
    int* pFirst = &pValues[nFirst];
    int tSecond = *pSecond;
    // non-original: held in a one-member struct, which gives the original's register choice
    struct Holder { int value; };
    Holder tFirst;
    tFirst.value = *pFirst;
    *pFirst = tSecond;
    // non-original: compiler barrier, keeps the original order of the two stores
    _ReadWriteBarrier();
    *pSecond = tFirst.value;
}
