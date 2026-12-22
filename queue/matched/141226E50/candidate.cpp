// bgs::protocol::ContentHandle::~ContentHandle, as protoc wrote it in content_handle_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_DTOR __declspec(noinline)
#include "bgs/low/pb/client/content_handle_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

// the constructor makes the compiler emit the vtable and its deleting destructor (a helper: not compared)
bgs::protocol::ContentHandle::ContentHandle() {}

// 0x0000000141226E50 thunk vdtor:bgs::protocol::ContentHandle
