struct Object_1401196D0
{
    char pad000[0xA8];
    void* pAttachment;                      // 0xA8
    char padB0[0x74];
    unsigned int nFlags124;                 // 0x124
    unsigned int nFlags128;                 // 0x128
};

void sub_0000000140098090(void* pAttachment);   // 0x0000000140098090
void sub_00000001401300B0(Object_1401196D0* pObject);   // 0x00000001401300B0
// iblis: differs the float argument is not set here; the caller passes on whatever xmm1 holds

// For an object with flag 0x8000000: marks it (0x10000) and drops its attachment, or, with none, hands it on.
// 0x00000001401196D0
void sub_00000001401196D0(Object_1401196D0* pObject)
{
    if (!pObject || !(pObject->nFlags128 & 0x8000000))
        return;

    pObject->nFlags124 |= 0x10000;
    if (pObject->pAttachment)
    {
        sub_0000000140098090(pObject->pAttachment);
        pObject->pAttachment = 0;
        return;
    }

    sub_00000001401300B0(pObject);
}
