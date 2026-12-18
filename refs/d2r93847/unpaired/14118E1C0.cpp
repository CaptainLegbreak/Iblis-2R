// Runs 0x14117D1F0 on the member at +0x450 of the owner (+0x10) with the value at +0x2E0, when there is one.
// D2RLoader overwrote the first six bytes (a leaf, so no prologue): they are taken here as a flag test that skips
// to the same return; which flag it tests is a guess, since those bytes are not in the image.

struct sub_000000014118E1C0_Owner
{
    char _unk0x000[0x450];
    char tMember;                                    // +0x450
};

struct sub_000000014118E1C0_Object
{
    char _unk0x000[0x8];
    bool bEnabled;                                   // +0x08 (guessed: the overwritten test)
    char _unk0x009[0x7];
    sub_000000014118E1C0_Owner* pOwner;              // +0x10
    char _unk0x018[0x2C8];
    void* pValue;                                    // +0x2E0
};

void sub_000000014117D1F0(void* pMember, void* pValue);   // 0x000000014117D1F0

// 0x000000014118E1C0
void sub_000000014118E1C0(sub_000000014118E1C0_Object* pObject)
{
    if (pObject->bEnabled && pObject->pValue)
    {
        sub_000000014117D1F0(&pObject->pOwner->tMember, pObject->pValue);
    }
}
