// iblis: eh:a
void sub_000000014140C3A0(void* pObject);   // 0x000000014140C3A0

struct Obj_1413D8840
{
    void* pObject;   // 0x00
};

// 0x00000001413D8840
void sub_00000001413D8840(Obj_1413D8840* pThis)
{
    try
    {
        sub_000000014140C3A0(pThis->pObject);
    }
    catch (...)
    {
    }
}
