struct D2Object140CB0CD0Strc
{
    char pad0x00[0x170];
    void* pLoadingScreen;               // 0x170
};

struct Entry_00000001405F7C10;
struct Object_00000001405F7C10;
Entry_00000001405F7C10* sub_00000001405F7C10(Object_00000001405F7C10* pObject, const char* szName);   // 0x00000001405F7C10

// 0x0000000140CB0CD0
void sub_0000000140CB0CD0(D2Object140CB0CD0Strc* pObject)
{
    pObject->pLoadingScreen = ((void*)sub_00000001405F7C10((Object_00000001405F7C10*)pObject, "LoadingScreen"));
}
