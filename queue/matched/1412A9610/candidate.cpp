// bgs::protocol::Provider::New, as protoc wrote it in embed_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_KEPT_EMPTY_STRING
#define IBLIS_LOCAL
#include "bgs/low/pb/client/embed_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
// written by this file alone (protobuf_AddDesc), which whole-program optimisation knew
static Provider* Provider_default_instance_;   // 0x0000000141E104A8
}  // namespace protocol
}  // namespace bgs

IBLIS_SHCTOR void bgs::protocol::Provider::SharedCtor() {
  ::google::protobuf::internal::GetEmptyString();
  _cached_size_ = 0;
  name_ = const_cast< ::google::protobuf::string*>(&::google::protobuf::internal::GetEmptyStringAlreadyInited());
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}

IBLIS_CTOR bgs::protocol::Provider::Provider()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:bgs.protocol.Provider)
}

IBLIS_SHDTOR void bgs::protocol::Provider::SharedDtor() {
  if (name_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
    delete name_;
  }
  if (this != Provider_default_instance_) {
  }
}

IBLIS_DTOR bgs::protocol::Provider::~Provider() {
  // @@protoc_insertion_point(destructor:bgs.protocol.Provider)
  SharedDtor();
}

// 0x00000001412A9610
bgs::protocol::Provider* bgs::protocol::Provider::New() const {
  return new Provider;
}
