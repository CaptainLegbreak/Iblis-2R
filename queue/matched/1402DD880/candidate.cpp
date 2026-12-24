struct String_1400357E0;
struct String_1400357E0
{
    String_1400357E0& append(const char* pText, unsigned long long nLength);   // 0x000000014005EEE0
};

// 0x00000001402DD880
void sub_00000001402DD880(char* pThis, void* pData, int nCount)
{
    ((String_1400357E0*)(*(void**)(pThis + 8)))->append((const char*)pData, nCount);
}
