// bgs::protocol::Variant::~Variant, as protoc wrote it in attribute_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_DTOR __declspec(noinline)
#define IBLIS_SHDTOR __forceinline
#include "bgs/low/pb/client/attribute_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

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
  if (this != default_instance_) {
    delete entity_id_value_;
  }
}

// 0x00000001411130D0
IBLIS_DTOR bgs::protocol::Variant::~Variant() {
  // @@protoc_insertion_point(destructor:bgs.protocol.Variant)
  SharedDtor();
}
