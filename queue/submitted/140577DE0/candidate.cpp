extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
struct Unk140577DE0
{
    char unk0x00[0x38];
    unsigned short* pIndices;               // 0x38
};

// 0x0000000140577DE0
void sub_0000000140577DE0(Unk140577DE0* pThis, __int64 nFirst, __int64 nSecond)
{
    unsigned short* pIndices = pThis->pIndices;
    unsigned short* pSecond = &pIndices[nSecond];
    unsigned short* pFirst = &pIndices[nFirst];
    unsigned short tSecond = *pSecond;
    // non-original: held in a one-member struct, which gives the original's register choice
    struct Holder { unsigned short value; };
    Holder tFirst;
    tFirst.value = *pFirst;
    *pFirst = tSecond;
    // non-original: compiler barrier, keeps the original order of the two stores
    _ReadWriteBarrier();
    *pSecond = tFirst.value;
}
