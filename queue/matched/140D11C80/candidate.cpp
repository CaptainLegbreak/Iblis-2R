void sub_0000000140D32970(void* pTarget, int nFirst, int nKind, int nValue);   // 0x0000000140D32970

struct Object_140D11C80
{
    char _unk0x0[0x38];
    void* p38;                                       // 0x38
    char _unk0x40[0x10];
    void* p50;                                       // 0x50
    char _unk0x58[0x20];
    const char* szName;                              // 0x78
};

inline int GetLength(const char* szText)
{
    const char* pEnd = szText;
    while (*pEnd)
        ++pEnd;
    return (int)(pEnd - szText);
}

// 0x0000000140D11C80
int sub_0000000140D11C80(Object_140D11C80* pObject, void* pTarget)
{
    sub_0000000140D32970(pTarget, 0, 0x40, 0xA8);
    if (pObject->szName)
        sub_0000000140D32970(pTarget, 0, 2, GetLength(pObject->szName) + 1);
    if (pObject->p50)
        sub_0000000140D32970(pTarget, 0, 0x40, 0xA8);
    if (pObject->p38)
        sub_0000000140D32970(pTarget, 0, 0x4000, 0x1E0);
    return 0;
}
