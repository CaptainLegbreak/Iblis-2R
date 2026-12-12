extern "C" unsigned int __cdecl _rotr(unsigned int nValue, int nShift);
#pragma intrinsic(_rotr)

// 0x000000014023D5E0
void sub_000000014023D5E0(unsigned int* pValue)
{
    *pValue = _rotr(*pValue, 2) + 0xB46ADAF;
}
