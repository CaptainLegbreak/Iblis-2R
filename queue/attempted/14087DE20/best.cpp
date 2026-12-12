struct alignas(16) Pair_14087DE20
{
	float a[8];
};

struct Input_14087DE20
{
	char pad00[0x40];
	float a[4];   // +0x40
};

struct Solver_14087DE20
{
	char aData[0x20];

	Pair_14087DE20 Solve(const float* pInput);   // 0x0000000140D56720
};

struct Output_14087DE20
{
	char pad00[0x20];
	Solver_14087DE20 tSolver;   // +0x20
	Pair_14087DE20 tResult;     // +0x40
};

// 0x000000014087DE20
void sub_000000014087DE20(void* pUnused, Input_14087DE20* pInput, Output_14087DE20* pOutput)
{
	pOutput->tResult = pOutput->tSolver.Solve(pInput->a);
}
