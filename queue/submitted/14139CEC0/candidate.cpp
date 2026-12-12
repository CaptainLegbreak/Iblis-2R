// 0x000000014139CEC0
int sub_000000014139CEC0(void* p1, void* p2, const char* pBegin, const char* pEnd, unsigned long long nMax)
{
    long long n = pEnd - pBegin;
    if (n > 0x7FFFFFFF)
        n = 0x7FFFFFFF;
    return (int)((unsigned long long)n < nMax ? n : nMax);
}
