typedef decltype(nullptr) nullptr_t;
template <class T> struct RemoveRef { typedef T Type; };
template <class T> struct RemoveRef<T&> { typedef T Type; };
template <class T> inline typename RemoveRef<T>::Type&& Move(T&& t) { return static_cast<typename RemoveRef<T>::Type&&>(t); }

struct Handle_140479DD0
{
	int nId;
	Handle_140479DD0(Handle_140479DD0&& tOther) : nId(tOther.nId) { tOther.nId = 0; }
	~Handle_140479DD0();
};

struct Result_140479DD0
{
	void* p;
	~Result_140479DD0();
};

struct Inner_140479DD0
{
	Result_140479DD0 Add(Handle_140479DD0 tHandle);   // 0x0000000140479B40
};

struct Outer_140479DD0
{
	char pad00[8];
	Inner_140479DD0 tInner;   // +0x08
	Result_140479DD0 Add(Handle_140479DD0&& tHandle);
};

// 0x0000000140479DD0
Result_140479DD0 Outer_140479DD0::Add(Handle_140479DD0&& tHandle)
{
	return tInner.Add(Move(tHandle));
}
