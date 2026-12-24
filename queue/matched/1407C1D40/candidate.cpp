int* sub_00000001407C1C30(void* pObject);   // 0x00000001407C1C30
// iblis: differs this unit's own view of the types; same registers and sizes
void sub_00000001407C55C0(void* pObject, int nId);   // 0x00000001407C55C0
// iblis: differs this unit's own view of the types; same registers and sizes

// 0x00000001407C1D40
void sub_00000001407C1D40(void* pObject, int nId)
{
    // non-original: a lambda around the body; its copies give the parameters the original's registers
    [&, pObject]() mutable
    {
        auto& pObject2 = pObject;
        if (--*sub_00000001407C1C30(pObject2) <= 0)
        {
            sub_00000001407C55C0(pObject2, nId);
        }
    }();
}
