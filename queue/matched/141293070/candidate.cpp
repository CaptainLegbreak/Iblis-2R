// bgs::protocol::FloatFieldRestriction::New, as protoc wrote it in field_options.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_LOCAL
#include "bgs/low/pb/client/global_extensions/field_options.pb.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
// written by this file alone (protobuf_AddDesc), which whole-program optimisation knew
static FloatFieldRestriction* FloatFieldRestriction_default_instance_;   // 0x0000000141E103E0
}  // namespace protocol
}  // namespace bgs

IBLIS_SHCTOR void bgs::protocol::FloatFieldRestriction::SharedCtor() {
  _cached_size_ = 0;
  limits_ = NULL;
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}

IBLIS_CTOR bgs::protocol::FloatFieldRestriction::FloatFieldRestriction()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:bgs.protocol.FloatFieldRestriction)
}

IBLIS_SHDTOR void bgs::protocol::FloatFieldRestriction::SharedDtor() {
  if (this != FloatFieldRestriction_default_instance_) {
    delete limits_;
  }
}

IBLIS_DTOR bgs::protocol::FloatFieldRestriction::~FloatFieldRestriction() {
  // @@protoc_insertion_point(destructor:bgs.protocol.FloatFieldRestriction)
  SharedDtor();
}

// 0x0000000141293070
bgs::protocol::FloatFieldRestriction* bgs::protocol::FloatFieldRestriction::New() const {
  return new FloatFieldRestriction;
}
