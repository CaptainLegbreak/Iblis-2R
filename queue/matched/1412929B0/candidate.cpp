// bgs::protocol::UnsignedFieldRestriction::New, as protoc wrote it in field_options.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_LOCAL
#include "bgs/low/pb/client/global_extensions/field_options.pb.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
// written by this file alone (protobuf_AddDesc), which whole-program optimisation knew
static UnsignedFieldRestriction* UnsignedFieldRestriction_default_instance_;   // 0x0000000141E103D0
}  // namespace protocol
}  // namespace bgs

IBLIS_SHCTOR void bgs::protocol::UnsignedFieldRestriction::SharedCtor() {
  _cached_size_ = 0;
  limits_ = NULL;
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}

IBLIS_CTOR bgs::protocol::UnsignedFieldRestriction::UnsignedFieldRestriction()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:bgs.protocol.UnsignedFieldRestriction)
}

IBLIS_SHDTOR void bgs::protocol::UnsignedFieldRestriction::SharedDtor() {
  if (this != UnsignedFieldRestriction_default_instance_) {
    delete limits_;
  }
}

IBLIS_DTOR bgs::protocol::UnsignedFieldRestriction::~UnsignedFieldRestriction() {
  // @@protoc_insertion_point(destructor:bgs.protocol.UnsignedFieldRestriction)
  SharedDtor();
}

// 0x00000001412929B0
bgs::protocol::UnsignedFieldRestriction* bgs::protocol::UnsignedFieldRestriction::New() const {
  return new UnsignedFieldRestriction;
}
