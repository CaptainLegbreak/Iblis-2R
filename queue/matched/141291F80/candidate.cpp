// bgs::protocol::SignedFieldRestriction::New, as protoc wrote it in field_options.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_LOCAL
#include "bgs/low/pb/client/global_extensions/field_options.pb.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
// written by this file alone (protobuf_AddDesc), which whole-program optimisation knew
static SignedFieldRestriction* SignedFieldRestriction_default_instance_;   // 0x0000000141E103A8
}  // namespace protocol
}  // namespace bgs

IBLIS_SHCTOR void bgs::protocol::SignedFieldRestriction::SharedCtor() {
  _cached_size_ = 0;
  limits_ = NULL;
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}

IBLIS_CTOR bgs::protocol::SignedFieldRestriction::SignedFieldRestriction()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:bgs.protocol.SignedFieldRestriction)
}

IBLIS_SHDTOR void bgs::protocol::SignedFieldRestriction::SharedDtor() {
  if (this != SignedFieldRestriction_default_instance_) {
    delete limits_;
  }
}

IBLIS_DTOR bgs::protocol::SignedFieldRestriction::~SignedFieldRestriction() {
  // @@protoc_insertion_point(destructor:bgs.protocol.SignedFieldRestriction)
  SharedDtor();
}

// 0x0000000141291F80
bgs::protocol::SignedFieldRestriction* bgs::protocol::SignedFieldRestriction::New() const {
  return new SignedFieldRestriction;
}
