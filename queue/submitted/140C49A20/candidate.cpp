inline int NextCharacter(const unsigned char*& p) { const int n = *p; ++p; return n; }
inline int CompareText(const char* pA, const char* pB)
{
    const unsigned char* p = reinterpret_cast<const unsigned char*>(pA);
    const unsigned char* q = reinterpret_cast<const unsigned char*>(pB);
    int a = NextCharacter(p);
    int b = NextCharacter(q);
    while (a && a == b)
    {
        a = NextCharacter(p);
        b = NextCharacter(q);
    }
    return a - b;
}
struct Widget_140C49A20
{
    void* pVtbl;                                // 0x00
    const char* szName;                         // 0x08
};
struct List_14064BCC0
{
    char a00[0x58];
    Widget_140C49A20** ppChildren;              // 0x58
    unsigned long long nChildren;               // 0x60

    __forceinline Widget_140C49A20* GetChild(int nChild) const
    {
        return nChild >= 0 && static_cast<unsigned int>(nChild) < nChildren ? ppChildren[nChild] : nullptr;
    }
    void SetOpen(int nChild, bool bOpen);   // 0x000000014064BCC0
};
struct Object_140C48680
{
    char pad0[0x178];
    List_14064BCC0* pRows;                      // 0x178
    char a180[0x20];
    void* pFirst;                               // 0x1a0
};
void sub_0000000140C8EE70(Object_140C48680* pObject);   // 0x0000000140C8EE70

// Closes the rows that only explain a setting, then goes on as every settings page does.
// 0x0000000140C49A20
void sub_0000000140C49A20(Object_140C48680* pObject)
{
    for (int i = 0; static_cast<unsigned long long>(i) < pObject->pRows->nChildren; ++i)
    {
        const char* const szName = pObject->pRows->GetChild(i)->szName;
        if (CompareText(szName, "Row OfflineNewGameSettingsEffectNote") == 0 || CompareText(szName, "Row OfflineDifficultyScaling") == 0
            || CompareText(szName, "Row OfflineSettingsEffectNote") == 0 || CompareText(szName, "Row OnlineSettingsEffectNote") == 0)
            pObject->pRows->SetOpen(i, false);
    }
    sub_0000000140C8EE70(pObject);
}
