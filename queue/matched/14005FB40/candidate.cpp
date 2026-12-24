struct IAllocator_415AEB00 { virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Free(void* pMemory); };

struct ICallable_14005FB40
{
	virtual void Destroy(bool bDelete);
};

// A type-erased callable with small-object storage.
struct Function_14005FB40
{
	IAllocator_415AEB00* pAllocator;   // 0x00
	ICallable_14005FB40* pCallable;    // 0x08
	char aStorage[0x18];               // 0x10

	void Reset()
	{
		if (pCallable)
		{
			pCallable->Destroy(false);
			if (pCallable != (ICallable_14005FB40*)aStorage)
				pAllocator->Free(pCallable);
			pCallable = nullptr;
		}
	}
};

// An intrusive list hook.
struct Hook_14005FB40
{
	Hook_14005FB40* pNext;     // 0x00
	Hook_14005FB40** ppPrev;   // 0x08

	void Unlink()
	{
		if (pNext)
		{
			*ppPrev = pNext;
			pNext->ppPrev = ppPrev;
		}
		ppPrev = nullptr;
		pNext = nullptr;
	}
};

struct Object_14005FB40
{
	char unk0x00[0x08];
	Function_14005FB40 tFunction;   // 0x08
	Hook_14005FB40 tHook;           // 0x30
};

// Unlinks the object from its list, then destroys its callable.
// 0x000000014005FB40
void sub_000000014005FB40(Object_14005FB40* pThis)
{
	pThis->tHook.Unlink();
	pThis->tFunction.Reset();
}
