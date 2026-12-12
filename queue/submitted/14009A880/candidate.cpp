struct sub_000000014009A880_Inner
{
    char unk0x00[0x18];
    bool bFlag;                     // +0x18
};

struct sub_000000014009A880_Object
{
    char unk0x00[0x8];
    sub_000000014009A880_Inner* pInner;   // +0x08
};

// 0x000000014009A880
void sub_000000014009A880(sub_000000014009A880_Object* pObject)
{
    pObject->pInner->bFlag = true;
}
