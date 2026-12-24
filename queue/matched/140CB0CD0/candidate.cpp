struct D2Object140CB0CD0Strc
{
    char pad0x00[0x170];
    void* pLoadingScreen;               // 0x170
    char pad0x178[0x8];
    char tText[0x28];                   // 0x180 (a string)
};

struct Entry_00000001405F7C10;
struct Object_00000001405F7C10;
Entry_00000001405F7C10* sub_00000001405F7C10(Object_00000001405F7C10* pObject, const char* szName);   // 0x00000001405F7C10

struct String_1400357E0
{
    String_1400357E0& assign(const char* pText, unsigned long long nLength);   // 0x00000001400648B0
};
struct Text_1418FEF80
{
    const char* pData;                  // 0x00
    unsigned long long nSize;           // 0x08
};
extern Text_1418FEF80 g_00000001418FEF80;   // 0x00000001418FEF80
// iblis: differs the same object, under the type this unit uses

// 0x0000000140CB0CD0
void sub_0000000140CB0CD0(D2Object140CB0CD0Strc* pObject)
{
    pObject->pLoadingScreen = ((void*)sub_00000001405F7C10((Object_00000001405F7C10*)pObject, "LoadingScreen"));
    reinterpret_cast<String_1400357E0*>(pObject->tText)->assign(g_00000001418FEF80.pData, g_00000001418FEF80.nSize);
}
