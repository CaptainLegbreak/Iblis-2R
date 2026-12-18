// Runs 0x141420D90 on the object, then sets its state (+0x08) to 3.

struct sub_000000014140A940_Object
{
    char _unk0x00[0x08];
    int nState;                                      // +0x08
};

void sub_0000000141420D90(sub_000000014140A940_Object* pObject);   // 0x0000000141420D90

// 0x000000014140A940
void sub_000000014140A940(sub_000000014140A940_Object* pObject)
{
    sub_0000000141420D90(pObject);
    pObject->nState = 3;
}
