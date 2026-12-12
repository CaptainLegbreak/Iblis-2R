typedef decltype(nullptr) nullptr_t;
template <class T> struct RemoveRef { typedef T Type; };
template <class T> struct RemoveRef<T&> { typedef T Type; };
template <class T> inline typename RemoveRef<T>::Type&& Move(T&& t) { return static_cast<typename RemoveRef<T>::Type&&>(t); }

struct Handle_14006C9F0
{
	int nId;
	Handle_14006C9F0(Handle_14006C9F0&& tOther) : nId(tOther.nId) { tOther.nId = 0; }
	~Handle_14006C9F0();
};

struct Result_14006C9F0
{
	void* p;
	~Result_14006C9F0();
};

struct Inner_14006C9F0
{
	Result_14006C9F0 Add(Handle_14006C9F0 tHandle);   // 0x00000001400654A0
};

struct Outer_14006C9F0
{
	char pad00[8];
	Inner_14006C9F0 tInner;   // +0x08
	Result_14006C9F0 Add(Handle_14006C9F0&& tHandle);
};

// 0x000000014006C9F0
Result_14006C9F0 Outer_14006C9F0::Add(Handle_14006C9F0&& tHandle)
{
	return tInner.Add(Move(tHandle));
}
