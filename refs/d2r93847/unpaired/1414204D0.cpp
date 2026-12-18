// 0x00000001414204D0  runs 0x14141F220, sets the state to 4 and stamps the time
// Sibling of the verified 0x141420540 (state 2): after 0x14141F220 the state (+0x08) becomes 4 and the
// performance counter (0x140A575F0) converted by 0x14122C280 is stored at +0xE8.

struct sub_00000001414204D0_Object
{
    char _unk0x00[0x08];
    int nState;                                      // +0x08
    char _unk0x0C[0xE8 - 0x0C];
    unsigned long long nTime;                        // +0xE8
};

void sub_000000014141F220(sub_00000001414204D0_Object* pObject);   // 0x000000014141F220
// iblis: differs called with only rcx set here (rdx and r8 are not loaded), as in the verified 0x141420540
long long sub_0000000140A575F0();   // 0x0000000140A575F0
unsigned long long sub_000000014122C280(long long nCounter);   // 0x000000014122C280

// 0x00000001414204D0
void sub_00000001414204D0(sub_00000001414204D0_Object* pObject)
{
    sub_000000014141F220(pObject);
    pObject->nState = 4;
    pObject->nTime = sub_000000014122C280(sub_0000000140A575F0());
}
