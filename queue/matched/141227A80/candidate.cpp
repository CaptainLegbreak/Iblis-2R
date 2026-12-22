// bgs::protocol::TitleIconContentHandle::New, as protoc wrote it in content_handle_types.pb.cc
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

IBLIS_SHCTOR void bgs::protocol::TitleIconContentHandle::SharedCtor() {
  _cached_size_ = 0;
  title_id_ = 0u;
  content_handle_ = NULL;
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}

IBLIS_CTOR bgs::protocol::TitleIconContentHandle::TitleIconContentHandle()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:bgs.protocol.TitleIconContentHandle)
}

IBLIS_SHDTOR void bgs::protocol::TitleIconContentHandle::SharedDtor() {
  if (this != TitleIconContentHandle_default_instance_) {
    delete content_handle_;
  }
}

IBLIS_DTOR bgs::protocol::TitleIconContentHandle::~TitleIconContentHandle() {
  // @@protoc_insertion_point(destructor:bgs.protocol.TitleIconContentHandle)
  SharedDtor();
}

// 0x0000000141227A80
bgs::protocol::TitleIconContentHandle* bgs::protocol::TitleIconContentHandle::New() const {
  return new TitleIconContentHandle;
}
