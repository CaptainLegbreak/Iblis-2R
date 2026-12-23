struct sub_0000000140BBE9B0_Object
{
    char _00[0x10];
    int nId;
};

struct HWND__;
extern HWND__* g_0000000141F26598;   // 0x0000000141F26598
void sub_0000000140BB57A0(void* pTarget, int nFirst, int nSecond, int nThird, void* pFourth);   // 0x0000000140BB57A0

// 0x0000000140BBE9B0
int sub_0000000140BBE9B0(sub_0000000140BBE9B0_Object* pObject, int nId)
{
    if (nId == pObject->nId)
    {
        sub_0000000140BB57A0((void*)g_0000000141F26598, 3, 4, 0, nullptr);
    }

    return 0;
}
