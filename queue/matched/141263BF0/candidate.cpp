extern "C" void* _alloca(unsigned __int64 nSize);
#pragma intrinsic(_alloca)

// 0x0000000141263BF0
void sub_0000000141263BF0(unsigned __int64 nSize)
{
    int* pBuffer = (int*)_alloca(nSize);
    *pBuffer = 0;
}
