struct sub_000000014140C830_Object
{
    void* pUnknown;                                  // +0x00
    int bValue;                                      // +0x08
};

bool sub_000000014137FA30(sub_000000014140C830_Object* pObject);   // 0x000000014137FA30

// 0x000000014140C830
void sub_000000014140C830(sub_000000014140C830_Object* pObject)
{
    pObject->bValue = !sub_000000014137FA30(pObject);
}
