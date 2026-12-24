// bgs::protocol::Attribute::New, as protoc wrote it in attribute_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_KEPT_EMPTY_STRING
#define IBLIS_LOCAL
#include "bgs/low/pb/client/attribute_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
// written by this file alone (protobuf_AddDesc), which whole-program optimisation knew
static Attribute* Attribute_default_instance_;   // 0x0000000141E0F988
}  // namespace protocol
}  // namespace bgs

IBLIS_SHCTOR void bgs::protocol::Attribute::SharedCtor() {
  ::google::protobuf::internal::GetEmptyString();
  _cached_size_ = 0;
  name_ = const_cast< ::google::protobuf::string*>(&::google::protobuf::internal::GetEmptyStringAlreadyInited());
  value_ = NULL;
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}

IBLIS_CTOR bgs::protocol::Attribute::Attribute()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:bgs.protocol.Attribute)
}

IBLIS_SHDTOR void bgs::protocol::Attribute::SharedDtor() {
  if (name_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
    delete name_;
  }
  if (this != Attribute_default_instance_) {
    delete value_;
  }
}

IBLIS_DTOR bgs::protocol::Attribute::~Attribute() {
  // @@protoc_insertion_point(destructor:bgs.protocol.Attribute)
  SharedDtor();
}

// 0x0000000141198AE0
bgs::protocol::Attribute* bgs::protocol::Attribute::New() const {
  return new Attribute;
}
