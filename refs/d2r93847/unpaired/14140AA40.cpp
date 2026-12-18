// Runs 0x141380450 on the object, then sets its state (+0x08) to 3.

struct sub_000000014140AA40_Object
{
    char _unk0x00[0x08];
    int nState;                                      // +0x08
};

void sub_0000000141380450(sub_000000014140AA40_Object* pObject);   // 0x0000000141380450

// 0x000000014140AA40
void sub_000000014140AA40(sub_000000014140AA40_Object* pObject)
{
    sub_0000000141380450(pObject);
    pObject->nState = 3;
}
