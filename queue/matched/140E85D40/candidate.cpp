typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs caller passes unused 0 in edx so xor edx,edx hoists before the hook null check

class Object_0000000140E85D40
{
public:
    virtual void Destroy(int nFlags);
};

// 0x0000000140E85D40
void sub_0000000140E85D40(Object_0000000140E85D40* pObject)
{
    if (pObject)
    {
        pObject->Destroy(0);
        if (g_0000000141CF8068)
        {
            g_0000000141CF8068(pObject, 0);
        }
        else
        {
            sub_0000000140771F10(pObject, 0);
        }
    }
}
