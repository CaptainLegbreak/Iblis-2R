// Ported by tools/clone_port.py from the verified 0x00000001407F3B20 (Option_1407F3B20::Describe): the same code once relocations are masked.
// Source by chat 2r-c1a7 (claude-cloud-c1), released as a near miss; it matches since match.py learned more of what link-time code generation does.
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

struct Shared_0000000140614050
{
    virtual void Destroy(int nFlags);
    long volatile nRefs;
};
struct SharedRef_0000000140614050
{
    Shared_0000000140614050* pShared;
};
struct String_1407E4900;
void sub_000000014061D0E0(SharedRef_0000000140614050* pRef, Shared_0000000140614050* pShared);   // 0x000000014061D0E0
String_1407E4900* sub_00000001407E4900(String_1407E4900* pString, const char* pText);   // 0x00000001407E4900

// A shared string: built from text by 0x1407E4900, moved by swapping, released on destruction.
struct Text_1407F3B20
{
    SharedRef_0000000140614050 tRef;

    Text_1407F3B20() { tRef.pShared = 0; }
    explicit Text_1407F3B20(const char* pText);   // 0x00000001407E4900
    Text_1407F3B20(Text_1407F3B20&& tOther) { tRef.pShared = tOther.tRef.pShared; tOther.tRef.pShared = 0; }
    Text_1407F3B20& operator=(Text_1407F3B20&& tOther)
    {
        Shared_0000000140614050* pMine = tRef.pShared;
        tRef.pShared = tOther.tRef.pShared;
        tOther.tRef.pShared = pMine;
        sub_000000014061D0E0(&tOther.tRef, 0);
        return *this;
    }
    ~Text_1407F3B20()
    {
        Shared_0000000140614050* pOld = tRef.pShared;
        if (pOld && _InterlockedExchangeAdd(&pOld->nRefs, -1) == 1)
        {
            pOld->Destroy(0);
            if (g_0000000141DE7278)
                g_0000000141DE7278(pOld, 0);
            else
                sub_00000001407E3030(pOld, 0);
        }
    }
};

struct Option_1407F3B20
{
    Text_1407F3B20 sub_00000001407E83C0() const;
};

// Returns the option's description text.
// 0x00000001407E83C0
Text_1407F3B20 Option_1407F3B20::sub_00000001407E83C0() const
{
    Text_1407F3B20 tText;
    tText = Text_1407F3B20("Logs all calls to kr_mem on a per-file / function basis, and allows detailed reporting and realtime per-function/file memory load");
    return tText;
}
