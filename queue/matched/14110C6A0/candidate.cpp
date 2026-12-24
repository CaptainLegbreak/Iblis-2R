// WireFormatLite::WriteMessageNoVirtualToArray for a protobuf 2.6 generated message, out of line, with its serializer inlined
// as protoc 2.6.1 writes it (drafted by tools/pbtoarray.py from the tags and writers of the original).
#include "google/protobuf/io/coded_stream.h"
#include "google/protobuf/message.h"
#include "google/protobuf/unknown_field_set.h"
#include "google/protobuf/wire_format_lite.h"
#include "google/protobuf/repeated_field.h"
#include "google/protobuf/wire_format_lite_inl.h"
#include "google/protobuf/wire_format_lite_array_ltcg.h"
#include "google/protobuf/wire_format.h"

class Message_14110C6A0 : public ::google::protobuf::Message
{
public:
    inline bool has_field_18() const { return (_has_bits_[0] & 0x00000001u) != 0; }
    inline bool field_18() const { return field_18_; }
    inline bool has_field_19() const { return (_has_bits_[0] & 0x00000002u) != 0; }
    inline bool field_19() const { return field_19_; }
    inline bool has_field_1a() const { return (_has_bits_[0] & 0x00000004u) != 0; }
    inline bool field_1a() const { return field_1a_; }
    inline bool has_field_1c() const { return (_has_bits_[0] & 0x00000008u) != 0; }
    inline ::google::protobuf::int32 field_1c() const { return field_1c_; }
    inline bool has_field_1b() const { return (_has_bits_[0] & 0x00000010u) != 0; }
    inline bool field_1b() const { return field_1b_; }
    inline const ::google::protobuf::UnknownFieldSet& unknown_fields() const { return _unknown_fields_; }
    __forceinline ::google::protobuf::uint8* SerializeWithCachedSizesToArray(::google::protobuf::uint8* target) const;
    inline int GetCachedSize() const { return _cached_size_; }
private:
    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    bool field_18_;   // 0x18
    bool field_19_;   // 0x19
    bool field_1a_;   // 0x1A
    bool field_1b_;   // 0x1B
    ::google::protobuf::int32 field_1c_;   // 0x1C
};

__forceinline ::google::protobuf::uint8* Message_14110C6A0::SerializeWithCachedSizesToArray(
    ::google::protobuf::uint8* target) const {
  // optional bool field_18 = 3;
  if (has_field_18()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteBoolToArray(3, this->field_18(), target);
  }

  // optional bool field_19 = 4;
  if (has_field_19()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteBoolToArray(4, this->field_19(), target);
  }

  // optional bool field_1a = 5;
  if (has_field_1a()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteBoolToArray(5, this->field_1a(), target);
  }

  // optional int32 field_1c = 6;
  if (has_field_1c()) {
    target = ::google::protobuf::internal::Inline_WriteInt32ToArray(6, this->field_1c(), target);
  }

  // optional bool field_1b = 7;
  if (has_field_1b()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteBoolToArray(7, this->field_1b(), target);
  }

  if (!unknown_fields().empty()) {
    target = ::google::protobuf::internal::WireFormat::SerializeUnknownFieldsToArray(
        unknown_fields(), target);
  }
  return target;
}

namespace google {
namespace protobuf {
namespace internal {

template <>
// 0x000000014110C6A0
uint8* WireFormatLite::WriteMessageNoVirtualToArray<Message_14110C6A0>(int field_number, const Message_14110C6A0& value, uint8* target)
{
  target = WriteTagToArray(2, WIRETYPE_LENGTH_DELIMITED, target);   // the one its caller passes (LTCG)
  target = io::CodedOutputStream::WriteVarint32ToArray(value.Message_14110C6A0::GetCachedSize(), target);
  return value.Message_14110C6A0::SerializeWithCachedSizesToArray(target);
}

}  // namespace internal
}  // namespace protobuf
}  // namespace google
