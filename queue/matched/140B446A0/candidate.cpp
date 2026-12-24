struct sub_0000000140B446A0_Object
{
    char _00[0x10];
    int nId;
};

struct HWND__;
extern HWND__* g_0000000141E37328;   // 0x0000000141E37328
void sub_0000000140B3B830(void* pTarget, int nFirst, int nSecond, int nThird, void* pFourth);   // 0x0000000140B3B830

// 0x0000000140B446A0
int sub_0000000140B446A0(sub_0000000140B446A0_Object* pObject, int nId)
{
    if (nId == pObject->nId)
    {
        sub_0000000140B3B830((void*)g_0000000141E37328, 3, 4, 0, nullptr);
    }

    return 0;
}
