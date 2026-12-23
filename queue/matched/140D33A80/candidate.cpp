struct D2Object140D33A80Strc
{
    char pad0x00[0x170];
    void* pLoadingScreen;               // 0x170
};

struct Entry_0000000140667550;
struct Object_0000000140667550;
Entry_0000000140667550* sub_0000000140667550(Object_0000000140667550* pObject, const char* szName);   // 0x0000000140667550

// 0x0000000140D33A80
void sub_0000000140D33A80(D2Object140D33A80Strc* pObject)
{
    pObject->pLoadingScreen = ((void*)sub_0000000140667550((Object_0000000140667550*)pObject, "LoadingScreen"));
}
