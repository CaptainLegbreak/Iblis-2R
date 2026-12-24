struct Pair_1413AA700 { void* pFirst; void* pSecond; };
struct String_1400357E0
{
    String_1400357E0& assign(const char* pText, unsigned long long nLength);   // 0x00000001400648B0
};

// 0x00000001413AA700
void sub_00000001413AA700(void* pThis, const Pair_1413AA700* pPair)
{
    ((String_1400357E0*)((char*)pThis + 0xB0))->assign(reinterpret_cast<const char*>(pPair->pFirst), reinterpret_cast<unsigned __int64>(pPair->pSecond));
}
