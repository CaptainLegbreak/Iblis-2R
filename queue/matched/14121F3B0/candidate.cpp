// A protobuf 2.6 generated message's SerializeWithCachedSizesToArray
// as protoc 2.6.1 writes it (drafted by tools/pbtoarray.py from the tags and writers of the original).
#include "google/protobuf/io/coded_stream.h"
#include "google/protobuf/message.h"
#include "google/protobuf/unknown_field_set.h"
#include "google/protobuf/wire_format_lite.h"
#include "google/protobuf/repeated_field.h"
#include "google/protobuf/wire_format_lite_inl.h"
#include "google/protobuf/wire_format_lite_array_ltcg.h"
#include "google/protobuf/wire_format.h"

class Message_14118F2C0 : public ::google::protobuf::Message
{
};

namespace google {
namespace protobuf {
namespace internal {
template <>
uint8* WireFormatLite::WriteMessageNoVirtualToArray<Message_14118F2C0>(int field_number, const Message_14118F2C0& value, uint8* target);   // 0x000000014118EFD0
}  // namespace internal
}  // namespace protobuf
}  // namespace google

class Message_141196C00 : public ::google::protobuf::Message
{
};

namespace google {
namespace protobuf {
namespace internal {
template <>
uint8* WireFormatLite::WriteMessageNoVirtualToArray<Message_141196C00>(int field_number, const Message_141196C00& value, uint8* target);   // 0x0000000141196B40
}  // namespace internal
}  // namespace protobuf
}  // namespace google

class Message_14121F4B0 : public ::google::protobuf::Message
{
public:
    inline bool has_field_18() const { return (_has_bits_[0] & 0x00000001u) != 0; }
    inline const Message_14118F2C0& field_18() const { return field_18_ != NULL ? *field_18_ : *default_instance_->field_18_; }
    inline int field_20_size() const { return field_20_.size(); }
    inline const Message_141196C00& field_20(int index) const { return field_20_.Get(index); }
    inline bool has_field_40() const { return (_has_bits_[0] & 0x00000004u) != 0; }
    inline bool field_40() const { return field_40_; }
    inline bool has_field_38() const { return (_has_bits_[0] & 0x00000008u) != 0; }
    inline const Message_14118F2C0& field_38() const { return field_38_ != NULL ? *field_38_ : *default_instance_->field_38_; }
    inline const ::google::protobuf::UnknownFieldSet& unknown_fields() const { return _unknown_fields_; }
    static Message_14121F4B0* default_instance_;   // 0x0000000141E0FF58
    ::google::protobuf::uint8* SerializeWithCachedSizesToArray(::google::protobuf::uint8* target) const;
    inline int GetCachedSize() const { return _cached_size_; }
private:
    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    Message_14118F2C0* field_18_;   // 0x18
    ::google::protobuf::RepeatedPtrField< Message_141196C00 > field_20_;   // 0x20
    Message_14118F2C0* field_38_;   // 0x38
    bool field_40_;   // 0x40
};

// 0x000000014121F3B0
::google::protobuf::uint8* Message_14121F4B0::SerializeWithCachedSizesToArray(
    ::google::protobuf::uint8* target) const {
  // optional .Message_14118F2C0 field_18 = 1;
  if (has_field_18()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteMessageNoVirtualToArray(
        1, this->field_18(), target);
  }

  // repeated .Message_141196C00 field_20 = 2;
  for (int i = 0; i < this->field_20_size(); i++) {
    target = ::google::protobuf::internal::WireFormatLite::WriteMessageNoVirtualToArray(
        2, this->field_20(i), target);
  }

  // optional bool field_40 = 3;
  if (has_field_40()) {
    target = ::google::protobuf::internal::Inline_WriteBoolToArray(3, this->field_40(), target);
  }

  // optional .Message_14118F2C0 field_38 = 4;
  if (has_field_38()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteMessageNoVirtualToArray(
        4, this->field_38(), target);
  }

  if (!unknown_fields().empty()) {
    target = ::google::protobuf::internal::WireFormat::SerializeUnknownFieldsToArray(
        unknown_fields(), target);
  }
  return target;
}
