// A thread entry: runs the object's second virtual (+0x08), ends the thread with code 0 (0x1412F1740) and
// returns 0.

struct sub_00000001412915A0_Runnable
{
    virtual void vf00();
    virtual void Run();
};

void sub_00000001412F1740(unsigned int nExitCode);   // 0x00000001412F1740

// 0x00000001412915A0
unsigned int sub_00000001412915A0(sub_00000001412915A0_Runnable* pRunnable)
{
    pRunnable->Run();
    sub_00000001412F1740(0);
    return 0;
}
