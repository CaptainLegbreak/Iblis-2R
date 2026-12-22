// bgs::protocol::Variant::~Variant, as protoc wrote it in attribute_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_SHDTOR __forceinline
#define IBLIS_LOCAL
#include "bgs/low/pb/client/attribute_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
// written by this file alone (protobuf_AddDesc), which whole-program optimisation knew
static Variant* Variant_default_instance_;   // 0x0000000141E0F990
}  // namespace protocol
}  // namespace bgs

IBLIS_SHDTOR void bgs::protocol::Variant::SharedDtor() {
  if (string_value_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
    delete string_value_;
  }
  if (blob_value_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
    delete blob_value_;
  }
  if (message_value_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
    delete message_value_;
  }
  if (fourcc_value_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
    delete fourcc_value_;
  }
  if (this != Variant_default_instance_) {
    delete entity_id_value_;
  }
}

IBLIS_DTOR bgs::protocol::Variant::~Variant() {
  // @@protoc_insertion_point(destructor:bgs.protocol.Variant)
  SharedDtor();
}

// the constructor makes the compiler emit the vtable and its deleting destructor (a helper: not compared)
bgs::protocol::Variant::Variant() {}

// 0x0000000141197730 thunk vdtor:bgs::protocol::Variant
