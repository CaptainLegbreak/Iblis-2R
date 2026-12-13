typedef void (*Free_0000000140F0A070)(void* pMemory, int nFlags);
extern Free_0000000140F0A070 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030

class Object_0000000140F0A070
{
public:
    virtual void Destroy(int nFlags);   // vtable slot 0
};

// 0x0000000140F0A070
void sub_0000000140F0A070(Object_0000000140F0A070* pObject)
{
    if (pObject)
    {
        pObject->Destroy(0);
        if (g_0000000141DE7278)
        {
            g_0000000141DE7278(pObject, 0);
        }
        else
        {
            sub_00000001407E3030(pObject, 0);
        }
    }
}
