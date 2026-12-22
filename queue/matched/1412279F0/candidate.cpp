// bgs::protocol::TitleIconContentHandle::~TitleIconContentHandle, as protoc wrote it in content_handle_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_LOCAL
#include "bgs/low/pb/client/content_handle_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
// written by this file alone (protobuf_AddDesc), which whole-program optimisation knew
static TitleIconContentHandle* TitleIconContentHandle_default_instance_;   // 0x0000000141E0FFA8
}  // namespace protocol
}  // namespace bgs

IBLIS_SHDTOR void bgs::protocol::TitleIconContentHandle::SharedDtor() {
  if (this != TitleIconContentHandle_default_instance_) {
    delete content_handle_;
  }
}

IBLIS_DTOR bgs::protocol::TitleIconContentHandle::~TitleIconContentHandle() {
  // @@protoc_insertion_point(destructor:bgs.protocol.TitleIconContentHandle)
  SharedDtor();
}

// the constructor makes the compiler emit the vtable and its deleting destructor (a helper: not compared)
bgs::protocol::TitleIconContentHandle::TitleIconContentHandle() {}

// 0x00000001412279F0 thunk vdtor:bgs::protocol::TitleIconContentHandle
