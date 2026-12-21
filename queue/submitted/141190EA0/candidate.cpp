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

class Message_14118E1C0 : public ::google::protobuf::Message
{
};

namespace google {
namespace protobuf {
namespace internal {
template <>
uint8* WireFormatLite::WriteMessageNoVirtualToArray<Message_14118E1C0>(int field_number, const Message_14118E1C0& value, uint8* target);   // 0x000000014118E0E0
}  // namespace internal
}  // namespace protobuf
}  // namespace google

class Message_141190EA0 : public ::google::protobuf::Message
{
public:
    inline bool has_field_30() const { return (_has_bits_[0] & 0x00000001u) != 0; }
    inline ::google::protobuf::uint32 field_30() const { return field_30_; }
    inline int field_18_size() const { return field_18_.size(); }
    inline const Message_14118E1C0& field_18(int index) const { return field_18_.Get(index); }
    inline const ::google::protobuf::UnknownFieldSet& unknown_fields() const { return _unknown_fields_; }
    __forceinline ::google::protobuf::uint8* SerializeWithCachedSizesToArray(::google::protobuf::uint8* target) const;
    inline int GetCachedSize() const { return _cached_size_; }
private:
    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    ::google::protobuf::RepeatedPtrField< Message_14118E1C0 > field_18_;   // 0x18
    ::google::protobuf::uint32 field_30_;   // 0x30
};

__forceinline ::google::protobuf::uint8* Message_141190EA0::SerializeWithCachedSizesToArray(
    ::google::protobuf::uint8* target) const {
  // optional uint32 field_30 = 3;
  if (has_field_30()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteUInt32ToArray(3, this->field_30(), target);
  }

  // repeated .Message_14118E1C0 field_18 = 4;
  for (int i = 0; i < this->field_18_size(); i++) {
    target = ::google::protobuf::internal::WireFormatLite::WriteMessageNoVirtualToArray(
        4, this->field_18(i), target);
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
// 0x0000000141190EA0
uint8* WireFormatLite::WriteMessageNoVirtualToArray<Message_141190EA0>(int field_number, const Message_141190EA0& value, uint8* target)
{
  target = WriteTagToArray(field_number, WIRETYPE_LENGTH_DELIMITED, target);
  target = io::CodedOutputStream::WriteVarint32ToArray(value.Message_141190EA0::GetCachedSize(), target);
  return value.Message_141190EA0::SerializeWithCachedSizesToArray(target);
}

}  // namespace internal
}  // namespace protobuf
}  // namespace google
