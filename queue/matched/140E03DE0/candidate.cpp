struct Machine_140E03DE0
{
    int* pState;                            // 0x00
};

int sub_0000000140E040E0(Machine_140E03DE0* pMachine);   // 0x0000000140E040E0
int sub_0000000140E042E0(Machine_140E03DE0* pMachine);   // 0x0000000140E042E0

// Runs the machine's first two steps until it reaches a final state: 1 for states 2, 3, 4 and 7, 0 for a failed
// step or any other state.
// 0x0000000140E03DE0
int sub_0000000140E03DE0(Machine_140E03DE0* pMachine)
{
    for (;;)
    {
        int nResult;
        switch (*pMachine->pState)
        {
        case 0:
            nResult = sub_0000000140E040E0(pMachine);
            break;
        case 1:
            nResult = sub_0000000140E042E0(pMachine);
            break;
        case 2:
        case 3:
        case 4:
        case 7:
            return 1;
        default:
            return 0;
        }
        if (!nResult)
            return 0;
    }
}
