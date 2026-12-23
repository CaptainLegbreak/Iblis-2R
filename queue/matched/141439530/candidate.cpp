struct Pair_141439530 { void* pFirst; void* pSecond; };
struct String_140035890
{
    String_140035890& assign(const char* pText, unsigned long long nLength);   // 0x0000000140069E00
};

// 0x0000000141439530
void sub_0000000141439530(void* pThis, const Pair_141439530* pPair)
{
    ((String_140035890*)((char*)pThis + 0xB0))->assign(reinterpret_cast<const char*>(pPair->pFirst), reinterpret_cast<unsigned __int64>(pPair->pSecond));
}
