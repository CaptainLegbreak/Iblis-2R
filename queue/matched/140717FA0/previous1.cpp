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

class Message_140717FA0 : public ::google::protobuf::Message
{
public:
    inline bool has_field_1c() const { return (_has_bits_[0] & 0x00000001u) != 0; }
    inline bool field_1c() const { return field_1c_; }
    inline bool has_field_18() const { return (_has_bits_[0] & 0x00000002u) != 0; }
    inline ::google::protobuf::uint32 field_18() const { return field_18_; }
    inline bool has_field_1d() const { return (_has_bits_[0] & 0x00000004u) != 0; }
    inline bool field_1d() const { return field_1d_; }
    inline bool has_field_1e() const { return (_has_bits_[0] & 0x00000008u) != 0; }
    inline bool field_1e() const { return field_1e_; }
    inline bool has_field_20() const { return (_has_bits_[0] & 0x00000010u) != 0; }
    inline ::google::protobuf::uint32 field_20() const { return field_20_; }
    inline const ::google::protobuf::UnknownFieldSet& unknown_fields() const { return _unknown_fields_; }
    __forceinline ::google::protobuf::uint8* SerializeWithCachedSizesToArray(::google::protobuf::uint8* target) const;
    inline int GetCachedSize() const { return _cached_size_; }
private:
    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    ::google::protobuf::uint32 field_18_;   // 0x18
    bool field_1c_;   // 0x1C
    bool field_1d_;   // 0x1D
    bool field_1e_;   // 0x1E
    ::google::protobuf::uint32 field_20_;   // 0x20
};

__forceinline ::google::protobuf::uint8* Message_140717FA0::SerializeWithCachedSizesToArray(
    ::google::protobuf::uint8* target) const {
  // optional bool field_1c = 1;
  if (has_field_1c()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteBoolToArray(1, this->field_1c(), target);
  }

  // optional uint32 field_18 = 2;
  if (has_field_18()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteUInt32ToArray(2, this->field_18(), target);
  }

  // optional bool field_1d = 3;
  if (has_field_1d()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteBoolToArray(3, this->field_1d(), target);
  }

  // optional bool field_1e = 4;
  if (has_field_1e()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteBoolToArray(4, this->field_1e(), target);
  }

  // optional uint32 field_20 = 5;
  if (has_field_20()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteUInt32ToArray(5, this->field_20(), target);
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
// 0x0000000140717FA0
uint8* WireFormatLite::WriteMessageNoVirtualToArray<Message_140717FA0>(int field_number, const Message_140717FA0& value, uint8* target)
{
  target = WriteTagToArray(field_number, WIRETYPE_LENGTH_DELIMITED, target);
  target = io::CodedOutputStream::WriteVarint32ToArray(value.Message_140717FA0::GetCachedSize(), target);
  return value.Message_140717FA0::SerializeWithCachedSizesToArray(target);
}

}  // namespace internal
}  // namespace protobuf
}  // namespace google
