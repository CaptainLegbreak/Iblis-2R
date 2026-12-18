struct sub_0000000141BBBA90_Tag
{
};

void sub_0000000141BBBAC0(void* pObject, sub_0000000141BBBA90_Tag tTag, void* pFirst, void* pSecond);   // 0x0000000141BBBAC0

// Constructor-style forwarder: passes an empty tag object by value (its byte is copied from an unwritten slot).
// 0x0000000141BBBA90
void* sub_0000000141BBBA90(void* pObject, void* pFirst, void* pSecond)
{
    sub_0000000141BBBAC0(pObject, sub_0000000141BBBA90_Tag(), pFirst, pSecond);
    return pObject;
}
