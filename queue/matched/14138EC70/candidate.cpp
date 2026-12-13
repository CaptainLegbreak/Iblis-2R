// Works out a flag from the fourth, fifth and eighth arguments and invokes the handler behind the tagged pointer in
// the tenth argument (virtual slot 1) with the flag, the fifth argument and the eighth argument as rvalue references,
// the call shape of a std::function-style invoker (MSVC materializes the temporaries right to left).
struct Handler14138EC70
{
    virtual void Slot0();
    virtual void Invoke(bool&& bFlag, int&& nValue, unsigned short&& nCode);
};

struct Holder14138EC70
{
    unsigned long long nTagged;   // bit 0 set: the rest is the handler's address
};

template <class T>
inline T Copy14138EC70(T value)
{
    return value;
}

inline void Call14138EC70(Holder14138EC70* pHolder, bool&& bFlag, int&& nValue, unsigned short&& nCode)
{
    Handler14138EC70* pHandler = (Handler14138EC70*)pHolder;
    if (*(const unsigned char*)pHolder & 1)
        pHandler = (Handler14138EC70*)(pHolder->nTagged & ~1ull);
    pHandler->Invoke(static_cast<bool&&>(bFlag), static_cast<int&&>(nValue), static_cast<unsigned short&&>(nCode));
}

// 0x000000014138EC70
void sub_000000014138EC70(void* pArg0, void* pArg1, void* pArg2, int nArg3, int nArg4, void* pArg5, void* pArg6,
                          unsigned short nArg7, void* pArg8, Holder14138EC70* pHolder)
{
    bool bFlag = nArg3 == 0 && nArg4 != 0 && nArg7 != 0;
    Call14138EC70(pHolder, Copy14138EC70(bFlag), Copy14138EC70(nArg4), Copy14138EC70(nArg7));
}
