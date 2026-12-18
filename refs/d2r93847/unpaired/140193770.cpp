// Updates the flags of the entry 0x1401518E0 returns, when there is one.

unsigned int* sub_00000001401518E0(void* pObject);   // 0x00000001401518E0

// 0x0000000140193770
void sub_0000000140193770(void* pObject)
{
    if (unsigned int* pFlags = sub_00000001401518E0(pObject))
    {
        *pFlags &= ~2u;
    }
}
