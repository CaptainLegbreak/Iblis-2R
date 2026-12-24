// bgs::protocol::presence::v1::FieldOperation::Clear, as protoc wrote it in presence_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/presence_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

// presence_types.pb.cc, inlined here by link-time code generation
__forceinline void bgs::protocol::presence::v1::FieldKey::Clear() {
#define OFFSET_OF_FIELD_(f) (reinterpret_cast<char*>(      \
  &reinterpret_cast<FieldKey*>(16)->f) - \
   reinterpret_cast<char*>(16))

#define ZR_(first, last) do {                              \
    size_t f = OFFSET_OF_FIELD_(first);                    \
    size_t n = OFFSET_OF_FIELD_(last) - f + sizeof(last);  \
    ::memset(&first, 0, n);                                \
  } while (0)

  ZR_(program_, field_);

#undef OFFSET_OF_FIELD_
#undef ZR_

  ::memset(_has_bits_, 0, sizeof(_has_bits_));
  mutable_unknown_fields()->Clear();
}

// presence_types.pb.cc, inlined here by link-time code generation
__forceinline void bgs::protocol::presence::v1::Field::Clear() {
  if (_has_bits_[0 / 32] & 3) {
    if (has_key()) {
      if (key_ != NULL) key_->::bgs::protocol::presence::v1::FieldKey::Clear();
    }
    if (has_value()) {
      if (value_ != NULL) value_->::bgs::protocol::Variant::Clear();
    }
  }
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
  mutable_unknown_fields()->Clear();
}

// 0x0000000141194720
void bgs::protocol::presence::v1::FieldOperation::Clear() {
  if (_has_bits_[0 / 32] & 3) {
    if (has_field()) {
      if (field_ != NULL) field_->::bgs::protocol::presence::v1::Field::Clear();
    }
    operation_ = 0;
  }
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
  mutable_unknown_fields()->Clear();
}
