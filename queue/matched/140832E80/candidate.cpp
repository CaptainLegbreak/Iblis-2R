int* sub_0000000140832D70(void* pObject);   // 0x0000000140832D70
// iblis: differs this unit's own view of the types; same registers and sizes
void sub_0000000140836780(void* pObject, int nId);   // 0x0000000140836780
// iblis: differs this unit's own view of the types; same registers and sizes

// 0x0000000140832E80
void sub_0000000140832E80(void* pObject, int nId)
{
    // non-original: a lambda around the body; its copies give the parameters the original's registers
    [&, pObject]() mutable
    {
        auto& pObject2 = pObject;
        if (--*sub_0000000140832D70(pObject2) <= 0)
        {
            sub_0000000140836780(pObject2, nId);
        }
    }();
}
