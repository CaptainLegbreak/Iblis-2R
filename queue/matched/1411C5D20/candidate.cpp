// bgs::protocol::Identity::New, as protoc wrote it in entity_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_LOCAL
#include "bgs/low/pb/client/entity_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
// written by this file alone (protobuf_AddDesc), which whole-program optimisation knew
static Identity* Identity_default_instance_;   // 0x0000000141E0FB78
}  // namespace protocol
}  // namespace bgs

IBLIS_SHCTOR void bgs::protocol::Identity::SharedCtor() {
  _cached_size_ = 0;
  account_id_ = NULL;
  game_account_id_ = NULL;
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}

IBLIS_CTOR bgs::protocol::Identity::Identity()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:bgs.protocol.Identity)
}

IBLIS_SHDTOR void bgs::protocol::Identity::SharedDtor() {
  if (this != Identity_default_instance_) {
    delete account_id_;
    delete game_account_id_;
  }
}

IBLIS_DTOR bgs::protocol::Identity::~Identity() {
  // @@protoc_insertion_point(destructor:bgs.protocol.Identity)
  SharedDtor();
}

// 0x00000001411C5D20
bgs::protocol::Identity* bgs::protocol::Identity::New() const {
  return new Identity;
}
