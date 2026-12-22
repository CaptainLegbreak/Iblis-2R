// bgs::protocol::Variant::Clear, as protoc wrote it in attribute_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_LOCAL
#include "bgs/low/pb/client/attribute_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x00000001411979D0
void bgs::protocol::Variant::Clear() {
#define OFFSET_OF_FIELD_(f) (reinterpret_cast<char*>(      \
  &reinterpret_cast<Variant*>(16)->f) - \
   reinterpret_cast<char*>(16))

#define ZR_(first, last) do {                              \
    size_t f = OFFSET_OF_FIELD_(first);                    \
    size_t n = OFFSET_OF_FIELD_(last) - f + sizeof(last);  \
    ::memset(&first, 0, n);                                \
  } while (0)

  if (_has_bits_[0 / 32] & 255) {
    ZR_(int_value_, float_value_);
    bool_value_ = false;
    if (has_string_value()) {
      if (string_value_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
        string_value_->clear();
      }
    }
    if (has_blob_value()) {
      if (blob_value_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
        blob_value_->clear();
      }
    }
    if (has_message_value()) {
      if (message_value_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
        message_value_->clear();
      }
    }
    if (has_fourcc_value()) {
      if (fourcc_value_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
        fourcc_value_->clear();
      }
    }
    uint_value_ = GOOGLE_ULONGLONG(0);
  }
  if (has_entity_id_value()) {
    if (entity_id_value_ != NULL) entity_id_value_->::bgs::protocol::EntityId::Clear();
  }

#undef OFFSET_OF_FIELD_
#undef ZR_

  ::memset(_has_bits_, 0, sizeof(_has_bits_));
  mutable_unknown_fields()->Clear();
}
