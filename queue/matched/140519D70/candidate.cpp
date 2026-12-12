class __multiple_inheritance Unk140519D70Target;
typedef void (Unk140519D70Target::*Unk140519D70Method)(void* pArg);

struct Unk140519D70
{
    void* p00;                              // 0x00
    Unk140519D70Method pfnMethod;                  // 0x08
    void* p18;                              // 0x18
    char* pTarget;                          // 0x20
};

// 0x0000000140519D70
void sub_0000000140519D70(Unk140519D70* pThis, void** ppArg)
{
    const Unk140519D70Method pfnMethod = pThis->pfnMethod;
    (reinterpret_cast<Unk140519D70Target*>(pThis->pTarget)->*pfnMethod)(*ppArg);
}
