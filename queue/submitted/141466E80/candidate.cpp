// iblis: eh:a
void sub_000000014149A9D0(void* pObject);   // 0x000000014149A9D0

struct Obj_141466E80
{
    void* pObject;   // 0x00
};

// 0x0000000141466E80
void sub_0000000141466E80(Obj_141466E80* pThis)
{
    try
    {
        sub_000000014149A9D0(pThis->pObject);
    }
    catch (...)
    {
    }
}
