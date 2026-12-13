extern "C" void* _alloca(unsigned __int64 nSize);
#pragma intrinsic(_alloca)

// 0x00000001412E86D0
void sub_00000001412E86D0(unsigned __int64 nSize)
{
    int* pBuffer = (int*)_alloca(nSize);
    *pBuffer = 0;
}
