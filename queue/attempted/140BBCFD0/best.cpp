void* sub_0000000141585E48(unsigned long long nSize);   // 0x0000000141585E48
// 0x0000000140BBCFD0
void* sub_0000000140BBCFD0(void* pAllocator, unsigned long long nSize, unsigned long long nAlignment)
{
    unsigned long long nAlign = 8 < nAlignment ? nAlignment : 8;
    unsigned long long nBlock = reinterpret_cast<unsigned long long>(sub_0000000141585E48(nSize + 8 + nAlign));
    if (nBlock == 0)
    {
        return nullptr;
    }
    unsigned long long nAlignMask = nAlign - 1;
    unsigned long long nAligned = (nBlock + 8 + nAlignMask + 1) & ~nAlignMask;
    reinterpret_cast<unsigned long long*>(nAligned)[-1] = nBlock;
    return reinterpret_cast<void*>(nAligned);
}
