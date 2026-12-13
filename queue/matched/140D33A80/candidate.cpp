struct D2Object140D33A80Strc
{
    char pad0x00[0x170];
    void* pLoadingScreen;               // 0x170
};

void* sub_0000000140667550(D2Object140D33A80Strc* pObject, const char* szName);   // 0x0000000140667550

// 0x0000000140D33A80
void sub_0000000140D33A80(D2Object140D33A80Strc* pObject)
{
    pObject->pLoadingScreen = sub_0000000140667550(pObject, "LoadingScreen");
}
