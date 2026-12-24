struct Object_000000014028D6D0
{
	char aPad00[0x30];
	void* p30;                      // +0x30
	char aPad38[0x10];
	void* p48;                      // +0x48
	int n50;                        // +0x50
	int n54;                        // +0x54
};

void sub_0000000140294180(bool bFirst, void* p48, void* p30, bool bSecond, int n50, int n54);   // 0x0000000140294180

// 0x000000014028D6D0
void sub_000000014028D6D0(Object_000000014028D6D0* pObject, bool bFirst, bool bSecond)
{
	sub_0000000140294180(bFirst, pObject->p48, pObject->p30, bSecond, pObject->n50, pObject->n54);
}
