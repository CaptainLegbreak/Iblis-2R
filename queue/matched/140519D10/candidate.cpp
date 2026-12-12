class __multiple_inheritance Unk140519D10Target;
typedef void (Unk140519D10Target::*Unk140519D10Method)(void* pArg, void* pExtra);

struct Unk140519D10
{
    void* p00;                              // 0x00
    Unk140519D10Method pfnMethod;                  // 0x08
    void* p18;                              // 0x18
    char* pTarget;                          // 0x20
};

// 0x0000000140519D10
void sub_0000000140519D10(Unk140519D10* pThis, void** ppArg, void* pExtra)
{
    const Unk140519D10Method pfnMethod = pThis->pfnMethod;
    (reinterpret_cast<Unk140519D10Target*>(pThis->pTarget)->*pfnMethod)(*ppArg, pExtra);
}
