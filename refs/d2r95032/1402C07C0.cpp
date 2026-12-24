// A function a calculation can call, and how many arguments it takes: -1 where that depends on what is asked for.
struct FormulaFunction_1402C07C0
{
    void* pFunction;   // 0x00
    int nArguments;    // 0x08
};
extern const unsigned char g_000000014163D690[];   // 0x000000014163D690

// Whether nArguments is the right number of arguments for the function nFunction; for function 8 its first argument
// (nKind) decides.
// 0x00000001402C07C0
bool sub_00000001402C07C0(void* pUnused, int nFunction, int nArguments, int nKind)
{
    const int nNeeded = reinterpret_cast<const FormulaFunction_1402C07C0*>(g_000000014163D690)[nFunction].nArguments;
    if (nNeeded == -1)
    {
        if (nFunction != 8)
            return false;
        int nNeededForKind;
        switch (nKind)
        {
        case 2:
        case 7:
            nNeededForKind = 1;
            break;
        case 0:
        case 1:
        case 3:
        case 4:
        case 5:
        case 6:
        case 8:
            nNeededForKind = 2;
            break;
        default:
            nNeededForKind = 0;
            break;
        }
        return nArguments == nNeededForKind;
    }
    return nArguments == nNeeded;
}
