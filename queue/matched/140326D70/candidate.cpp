struct String_140035890;
struct String_140035890
{
    String_140035890& append(const char* pText, unsigned long long nLength);   // 0x000000014005F130
};

// 0x0000000140326D70
void sub_0000000140326D70(char* pThis, void* pData, int nCount)
{
    ((String_140035890*)(*(void**)(pThis + 8)))->append((const char*)pData, nCount);
}
