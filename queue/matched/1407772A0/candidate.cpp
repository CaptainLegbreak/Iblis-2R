// Ported by tools/clone_port.py from the verified 0x0000000140782A00 (Option_140782A00::Describe): the same code once relocations are masked.
// Source by chat 2r-c1a7 (claude-cloud-c1), released as a near miss; it matches since match.py learned more of what link-time code generation does.
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

struct Shared_00000001405A5060
{
    virtual void Destroy(int nFlags);
    long volatile nRefs;
};
struct SharedRef_00000001405A5060
{
    Shared_00000001405A5060* pShared;
};
struct String_1407737E0;
void sub_00000001405AD780(SharedRef_00000001405A5060* pRef, Shared_00000001405A5060* pShared);   // 0x00000001405AD780
String_1407737E0* sub_00000001407737E0(String_1407737E0* pString, const char* pText);   // 0x00000001407737E0

// A shared string: built from text by 0x1407737E0, moved by swapping, released on destruction.
struct Text_140782A00
{
    SharedRef_00000001405A5060 tRef;

    Text_140782A00() { tRef.pShared = 0; }
    explicit Text_140782A00(const char* pText);   // 0x00000001407737E0
    Text_140782A00(Text_140782A00&& tOther) { tRef.pShared = tOther.tRef.pShared; tOther.tRef.pShared = 0; }
    Text_140782A00& operator=(Text_140782A00&& tOther)
    {
        Shared_00000001405A5060* pMine = tRef.pShared;
        tRef.pShared = tOther.tRef.pShared;
        tOther.tRef.pShared = pMine;
        sub_00000001405AD780(&tOther.tRef, 0);
        return *this;
    }
    ~Text_140782A00()
    {
        Shared_00000001405A5060* pOld = tRef.pShared;
        if (pOld && _InterlockedExchangeAdd(&pOld->nRefs, -1) == 1)
        {
            pOld->Destroy(0);
            if (g_0000000141CF8068)
                g_0000000141CF8068(pOld, 0);
            else
                sub_0000000140771F10(pOld, 0);
        }
    }
};

struct Option_140782A00
{
    Text_140782A00 sub_00000001407772A0() const;
};

// Returns the option's description text.
// 0x00000001407772A0
Text_140782A00 Option_140782A00::sub_00000001407772A0() const
{
    Text_140782A00 tText;
    tText = Text_140782A00("Logs all calls to kr_mem on a per-file / function basis, and allows detailed reporting and realtime per-function/file memory load");
    return tText;
}
