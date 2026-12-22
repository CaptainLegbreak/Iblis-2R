typedef decltype(nullptr) nullptr_t;
template <class T> struct RemoveRef { typedef T Type; };
template <class T> struct RemoveRef<T&> { typedef T Type; };
template <class T> inline typename RemoveRef<T>::Type&& Move(T&& t) { return static_cast<typename RemoveRef<T>::Type&&>(t); }

struct Handle_1400876C0
{
	int nId;
	Handle_1400876C0(Handle_1400876C0&& tOther) : nId(tOther.nId) { tOther.nId = 0; }
	~Handle_1400876C0();
};

struct Result_1400876C0
{
	void* p;
	~Result_1400876C0();
};

struct Inner_1400876C0
{
	Result_1400876C0* Add(Result_1400876C0* pResult, Handle_1400876C0* pHandle);   // 0x0000000140082110
};
// Non-original: the first argument seen as the slot it is spilled to. The original builds the moved handle in that slot, over the argument.
union Slot_1400876C0
{
	Inner_1400876C0* pInner;
	int nId;
};
inline void* operator new(unsigned long long, void* p) noexcept { return p; }

// Moves the handle into a temporary and hands it to the holder; the result is written to pResult.
// 0x00000001400876C0
Result_1400876C0* sub_00000001400876C0(Slot_1400876C0 tSlot, Result_1400876C0* pResult, Handle_1400876C0&& tHandle)
{
	Inner_1400876C0* const pInner = tSlot.pInner;
	pInner->Add(pResult, new (&tSlot) Handle_1400876C0(Move(tHandle)));
	return pResult;
}
