// bgs::protocol::v2::Attribute::New, as protoc wrote it in attribute_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_DTOR __declspec(noinline)
#define IBLIS_KEPT_EMPTY_STRING
#define IBLIS_LOCAL
#include "bgs/low/pb/client/api/client/v2/attribute_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
namespace v2 {
// written by this file alone (protobuf_AddDesc), which whole-program optimisation knew
static Attribute* Attribute_default_instance_;   // 0x0000000141E0FB88
}  // namespace v2
}  // namespace protocol
}  // namespace bgs

IBLIS_SHCTOR void bgs::protocol::v2::Attribute::SharedCtor() {
  ::google::protobuf::internal::GetEmptyString();
  _cached_size_ = 0;
  name_ = const_cast< ::google::protobuf::string*>(&::google::protobuf::internal::GetEmptyStringAlreadyInited());
  value_ = NULL;
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}

IBLIS_CTOR bgs::protocol::v2::Attribute::Attribute()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:bgs.protocol.v2.Attribute)
}

// 0x00000001411C7D80
bgs::protocol::v2::Attribute* bgs::protocol::v2::Attribute::New() const {
  return new Attribute;
}
