class Heap_1404938B0
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Free(void* pMemory);
};
struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18
void sub_0000000140063C80(void* pMemory, int nSize);   // 0x0000000140063C80
// iblis: differs the definition is recovered as void(); the sized delete takes the memory and its size
struct Screen_140495420
{
    ~Screen_140495420();   // 0x0000000140495420
};

// Scalar deleting destructor (compiler-made in the original): destroys, then frees when bit 0 of the flags is set,
// through the sized delete when bit 2 is set and the heap otherwise.
// 0x00000001404938B0
void* sub_00000001404938B0(char* pObject, unsigned int nFlags)
{
    ((Screen_140495420*)pObject)->~Screen_140495420();
    if (nFlags & 1)
    {
        if (!(nFlags & 4))
            ((Heap_1404938B0*)((char*)&g_0000000141998D18))->Free(pObject);
        else
            sub_0000000140063C80(pObject, 0xEA0);
    }
    return pObject;
}
