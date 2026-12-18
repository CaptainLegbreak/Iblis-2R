// 0x00000001404649F0  Source/D2Game/Missiles/MissMode.cpp
// D2R missile damage helper: replaces the damage record's callback with the one the skill builds for the
// missile's skill and level (0x14051E310 returns it by value; the old callback is destroyed and the new one moved in).
// Callback storage as in the verified damage units (0x140520720, 0x14045D9B0).

struct D2UnitStrc;

struct DamageCallbackObject
{
    virtual ~DamageCallbackObject();
};

struct DamageCallbackStorage
{
    unsigned long long nTaggedObject;
    unsigned char aInlineData[0x20];

    __forceinline DamageCallbackObject* GetObject()
    {
        // the tag test reads the low byte (the original tests the member with a byte compare)
        if (static_cast<unsigned char>(nTaggedObject) & 1)
            return reinterpret_cast<DamageCallbackObject*>(nTaggedObject & ~1ull);
        return reinterpret_cast<DamageCallbackObject*>(this);
    }

    void Reset();   // 0x000000014007F5F0
    void sub_0000000140449060(DamageCallbackStorage* pOther);   // 0x0000000140449060

    __forceinline ~DamageCallbackStorage()
    {
        if (auto* pObject = GetObject())
        {
            pObject->~DamageCallbackObject();
            Reset();
        }
    }

    __forceinline DamageCallbackStorage& operator=(DamageCallbackStorage&& tOther)
    {
        if (auto* pObject = GetObject())
        {
            pObject->~DamageCallbackObject();
            Reset();
        }
        sub_0000000140449060(&tOther);
        return *this;
    }
};

struct D2DamageStrc
{
    char _unk0x00[0x158];
    DamageCallbackStorage callback;                  // +0x158
};

int sub_00000001403BC450(D2UnitStrc* pMissile);   // 0x00000001403BC450
int sub_00000001403BB470(D2UnitStrc* pMissile);   // 0x00000001403BB470
DamageCallbackStorage sub_000000014051E310(int nSkillId, int nSkillLevel);   // 0x000000014051E310

// 0x00000001404649F0
void sub_00000001404649F0(D2UnitStrc* pMissile, D2DamageStrc* pDamage)
{
    const int nSkillId = sub_00000001403BC450(pMissile);
    pDamage->callback = sub_000000014051E310(nSkillId, sub_00000001403BB470(pMissile));
}
