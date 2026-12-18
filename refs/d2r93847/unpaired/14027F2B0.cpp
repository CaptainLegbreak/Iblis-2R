// 0x000000014027F2B0  finds a value in the object's int list (+0x168, count +0x188) and, when it is there, hands
// its index to 0x14027F2F0 with true
// D2Client.

struct sub_000000014027F2B0_Object
{
    char _unk0x000[0x168];
    int aValues[8];                                    // +0x168
    int nCount;                                        // +0x188
};

void sub_000000014027F2F0(sub_000000014027F2B0_Object* pObject, int nIndex, bool bFlag);   // 0x000000014027F2F0

// 0x000000014027F2B0
void sub_000000014027F2B0(sub_000000014027F2B0_Object* pObject, int nValue)
{
    for (int i = 0; i < pObject->nCount; ++i)
    {
        if (pObject->aValues[i] == nValue)
        {
            sub_000000014027F2F0(pObject, i, true);
            return;
        }
    }
}
