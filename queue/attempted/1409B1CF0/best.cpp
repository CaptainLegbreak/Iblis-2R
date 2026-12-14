extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

typedef void (*Free_1409B1CF0)(void* pMemory, int nFlags);
extern Free_1409B1CF0 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs the fallback free is called the same way as the free hook, with a zero flag in edx

struct Shared_1409B1CF0
{
    virtual void* Destroy(unsigned int nFlags);
    long volatile nRefs;                    // 0x08
};

struct Member_00000001415BD600;
void sub_0000000140843FB0(Member_00000001415BD600* pMember);   // 0x0000000140843FB0
void sub_0000000140978F90(void* pMember);   // 0x0000000140978F90

struct Member08_1409B1CF0
{
    char aData[0x90];
    ~Member08_1409B1CF0() { sub_0000000140843FB0((Member_00000001415BD600*)this); }
};

struct Ref_1409B1CF0
{
    Shared_1409B1CF0* pShared;
    ~Ref_1409B1CF0()
    {
        if (pShared && _InterlockedExchangeAdd(&pShared->nRefs, -1) == 1)
        {
            pShared->Destroy(0);
            if (g_0000000141DE7278)
                g_0000000141DE7278(pShared, 0);
            else
                sub_00000001407E3030(pShared, 0);
        }
    }
};

struct MemberA0_1409B1CF0
{
    char aData[0x10];
    ~MemberA0_1409B1CF0() { sub_0000000140978F90(this); }
};

class Object_1409B1CF0
{
public:
    virtual void Slot0();
    ~Object_1409B1CF0();

    Member08_1409B1CF0 tMember08;           // 0x08
    Ref_1409B1CF0 tShared;                  // 0x98
    MemberA0_1409B1CF0 tMemberA0;           // 0xA0
};

// 0x00000001409B1CF0
Object_1409B1CF0::~Object_1409B1CF0()
{
}
