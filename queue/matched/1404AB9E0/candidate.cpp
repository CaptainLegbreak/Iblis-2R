class __multiple_inheritance Unk1404AB9E0Target;
typedef void (Unk1404AB9E0Target::*Unk1404AB9E0Method)(void* pArg);

struct Unk1404AB9E0
{
    void* p00;                              // 0x00
    Unk1404AB9E0Method pfnMethod;                  // 0x08
    void* p18;                              // 0x18
    char* pTarget;                          // 0x20
};

// 0x00000001404AB9E0
void sub_00000001404AB9E0(Unk1404AB9E0* pThis, void** ppArg)
{
    const Unk1404AB9E0Method pfnMethod = pThis->pfnMethod;
    (reinterpret_cast<Unk1404AB9E0Target*>(pThis->pTarget)->*pfnMethod)(*ppArg);
}
