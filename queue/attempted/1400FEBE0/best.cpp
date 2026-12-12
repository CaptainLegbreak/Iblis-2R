struct sub_00000001400FEBE0_Handle
{
    float fA;
    float fB;
};

// 0x000000014006DD30
void* sub_000000014006DD30(unsigned long long nId, int nType);
// 0x00000001400BE470
void sub_00000001400BE470(void* pObject);

// 0x00000001400FEBE0
void sub_00000001400FEBE0(const sub_00000001400FEBE0_Handle* pHandle)
{
    sub_00000001400FEBE0_Handle tHandle = *pHandle;
    unsigned long long nBits = *(unsigned long long*)&tHandle;
    void* pObject = sub_000000014006DD30(nBits >> 24, (unsigned char)(nBits >> 8));
    if (pObject)
    {
        sub_00000001400BE470(pObject);
    }
}
