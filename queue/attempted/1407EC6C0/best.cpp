typedef void (*Free_00000001407EC6C0)(void* pMemory, int nFlags);
extern Free_00000001407EC6C0 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030

class Object_1407EC6C0
{
public:
    virtual void Destroy(int nFlags);
    char pad_0008[0xC];             // 0x08
    unsigned int nLow : 6;          // 0x14
    unsigned int nMode : 2;         // 0x14
};

// 0x00000001407EC6C0
void sub_00000001407EC6C0(Object_1407EC6C0* pObject)
{
    unsigned char nMode = pObject->nMode;
    pObject->Destroy(0);
    if (!(nMode & 1))
    {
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
