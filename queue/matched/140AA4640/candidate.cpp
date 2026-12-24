int sub_0000000140B3B3D0(void* pDest, char* pSource, unsigned long long nMax);   // 0x0000000140B3B3D0
unsigned long long sub_0000000140B3B480(char* pString);   // 0x0000000140B3B480

// Cuts the path down to its directory in place: terminates it after its last '/' or '\' (or at its start when it
// has none). 0x140B3B3D0 is first called with the path as both arguments and a limit of 0x104 (MAX_PATH).
// 0x0000000140AA4640
void sub_0000000140AA4640(char* pPath)
{
    sub_0000000140B3B3D0((void*)pPath, (char*)pPath, 0x104);
    char* pEnd = pPath;
    int c = *pPath;
    char* p = pPath + 1;
    while (c)
    {
        if (c == '/' || c == '\\')
            pEnd = p;
        c = *p++;
    }
    if (pEnd != pPath)
    {
        char* pTailLocal = pPath + sub_0000000140B3B480((char*)pPath);
    char*& pTail = pTailLocal;
        if (pEnd < pTail)
        {
            *pTail = '\0';
            return;
        }
    }
    *pEnd = '\0';
}
