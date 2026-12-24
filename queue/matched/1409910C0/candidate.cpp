
#include <cstring>

struct Object_1409910C0
{
    char unk0x00[0x78];
    int nInterpreterVersion;                // 0x78
};

// Option setter: accepts only "interpreter-version" (12 otherwise) and only the values 35 and 40 (7 otherwise).
// 0x00000001409910C0
int sub_00000001409910C0(Object_1409910C0* pThis, const char* szName, const int* pValue)
{
    int nResult = 0;
    if (strcmp(szName, "interpreter-version") == 0)
    {
        int nVersion = *pValue;
        if (nVersion == 35 || nVersion == 40)
            pThis->nInterpreterVersion = nVersion;
        else
            nResult = 7;
        return nResult;
    }
    return 12;
}
