class __multiple_inheritance Unk1404AB980Target;
typedef void (Unk1404AB980Target::*Unk1404AB980Method)(void* pArg, void* pExtra);

struct Unk1404AB980
{
    void* p00;                              // 0x00
    Unk1404AB980Method pfnMethod;                  // 0x08
    void* p18;                              // 0x18
    char* pTarget;                          // 0x20
};

// 0x00000001404AB980
void sub_00000001404AB980(Unk1404AB980* pThis, void** ppArg, void* pExtra)
{
    const Unk1404AB980Method pfnMethod = pThis->pfnMethod;
    (reinterpret_cast<Unk1404AB980Target*>(pThis->pTarget)->*pfnMethod)(*ppArg, pExtra);
}
